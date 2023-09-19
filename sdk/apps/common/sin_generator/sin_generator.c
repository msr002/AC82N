/*
 * @file  		sin_generator.c
 * @brief        DAC正弦信号发生器应用接口
 * @details		SIN_GENERATOR API
 * @author		JL
 * @date     	2023-06-19
 * @version  	V1.0
 * @copyright    Copyright:(c)JIELI  2011-2020  @ , All Rights Reserved.
 */

#include "sin_generator.h"
#include "dac_api.h"
#include "app_config.h"
#include "asm/hadc.h"

#define MAX_SYS_VOL			(31)		  	//最大音量等级
#define DEFUAL_SYS_VOL		(MAX_SYS_VOL)   //系统默认音量

//数字音量等级表
const u16 dac_digital_vol_tab[MAX_SYS_VOL + 1] = {
    0,     93,   111,  132,  158,  189,  226,  270,   323,  386,   //9
    462,   552,  660,  789,  943,  1127, 1347, 1610,  1925, 2301,  //19
    2751,  3288, 3930, 4698, 5616, 6713, 8025, 9592, 11466, 15200, //29
    16000, 16384												   //31
};

s8 sin_source_0[60] = {
    0x01, 0x00, 0x56, 0x0d, 0x19, 0x1a, 0xb4, 0x25, 0xad, 0x2f, 0x8f, 0x37,
    0x03, 0x3d, 0xcd, 0x3f, 0xce, 0x3f, 0x03, 0x3d, 0x8f, 0x37, 0xad, 0x2f,
    0xb5, 0x25, 0x18, 0x1a, 0x57, 0x0d, 0x01, 0x00, 0xaa, 0xf2, 0xe7, 0xe5,
    0x4a, 0xda, 0x53, 0xd0, 0x71, 0xc8, 0xfd, 0xc2, 0x33, 0xc0, 0x33, 0xc0,
    0xfd, 0xc2, 0x71, 0xc8, 0x53, 0xd0, 0x4b, 0xda, 0xe8, 0xe5, 0xaa, 0xf2,
};

s8 sin_source_1[20] = {
    0x01, 0x00, 0xb5, 0x25, 0x04, 0x3d, 0x02, 0x3d, 0xb5, 0x25,
    0x00, 0x00, 0x4b, 0xda, 0xfd, 0xc2, 0xfd, 0xc2, 0x4b, 0xda,
};

u32 dac_f[6] = {20, 30, 40, 50, 100, 150};

static u32 sin_buf_len;
static s8 *sin_buf_ptr = NULL;
static u32 sin_source_len;

/*
 * @brief DAC中断回调函数
 * @param priv: 回调参数，dac_buf: dac写数存入的buf指针，len: 写入数据长度
 */
__attribute__((noinline))
static void dac_isr_callback(s8 *priv, s8 *dac_buf, u32 len)
{
    u32 offset;
    u8 i, j, k;

    if (sin_buf_len < len) {
        memcpy(dac_buf, sin_buf_ptr, sin_buf_len);
        offset = sin_buf_len;
        len -= offset;
        sin_buf_len = sin_source_len;
        sin_buf_ptr = priv;
        j = len / sin_buf_len;
        k = len % sin_buf_len;
        for (i = 0; i < j; i++) {
            memcpy(dac_buf + offset, sin_buf_ptr, sin_buf_len);
            offset += sin_buf_len;
        }
        memcpy(dac_buf + offset, sin_buf_ptr, k);
        sin_buf_len -= k;
        sin_buf_ptr += k;
    } else {
        memcpy(dac_buf, sin_buf_ptr, len);
        sin_buf_len -= len;
        sin_buf_ptr += len;
    }
}

/*
 * @brief 关闭正弦信号发生器，关闭DAC
 */
void sin_generator_close(void)
{
    u8 ie_en = 0;
    hadc_pa_config(0, 0, HADC_PA_MUXP_SEL_AVBG, HADC_PA_MUXN_DACO_BIAS, HADC_PA_GAIN_SEL_M10db);
    dac_drv->close();
    dac_drv->ioctrl((void *)&ie_en, DAC_IE_CTL);
    dac_drv->analog_close();
}

/*
 * @brief 启动正弦信号发生器，启动DAC
 * @param enum sin_source sin: 正弦激励信号源频率
 */
__attribute__((noinline))
void sin_generator_start(enum sin_source sin)
{
    u8 ie_en = 1;
    u8 vol = DEFUAL_SYS_VOL;
    u32 dac_sr;
    s8 *sin_s = NULL;

    if (sin <= SIN_GENERATOR_50K) {
        sin_s = sin_source_0;
        sin_source_len = ARRAY_SIZE(sin_source_0);
    } else {
        sin_s = sin_source_1;
        sin_source_len = ARRAY_SIZE(sin_source_1);
    }

    dac_sr = dac_f[sin] * 1000 * (sin_source_len / 2);
    sin_buf_ptr = sin_s;
    sin_buf_len = sin_source_len;

    DAC_INF info = {
        .priv = (void *)sin_s,
        .def_sr = dac_sr,
        .dac_input = (dac_func)dac_isr_callback,
        .dac_mode = (dac_sr > 96000L) ? 1 : 0,
        .fs_2M_sr = 12000000L / dac_sr - 1,
        .dcc_en = 1,
    };

    sin_generator_close();

    hadc_pa_config(1, 0, HADC_PA_MUXP_SEL_AVBG, HADC_PA_MUXN_DACO_BIAS, HADC_PA_GAIN_SEL_M10db);

    dac_drv->ioctrl((void *)&vol, DAC_SET_MAX_VOL);
    dac_drv->ioctrl((void *)&vol, DAC_SET_CUR_VOL);
    dac_drv->ioctrl((void *)dac_digital_vol_tab, DAC_REG_VOL_TAB);

    dac_drv->open(&info);
    dac_drv->ioctrl((void *)&ie_en, DAC_IE_CTL);
    dac_drv->analog_open();
}
