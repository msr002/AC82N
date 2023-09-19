/*
* @file  		decode.c
* @brief        UMP3音频解码部分
* @details		UMP3 DECODER API
* @author		JL
* @date     	2023-06-09
* @version  	V1.0
* @copyright    Copyright:(c)JIELI  2011-2020  @ , All Rights Reserved.
 */

#include "apa_api.h"
#include "circular_buf.h"
#include "decode.h"
#include "app_config.h"
#include "asm/hwi.h"
#include "event.h"
#include "voice.h"
#include "if_decoder_ctrl.h"

#include "debug.h"
#define LOG_TAG	"[UMP3_DEC]"

#define DECODE_SOFT_ISR     		IRQ_SOFT0_IDX 	   //使用的软中断
#define DECODE_SOFT_ISR_PRIORITY    IRQ_SOFT0_PRIORITY //使用的软中断优先级
#define DEC_THRESHOLD_VALUE 		(720*2L)   		   //apa_cbuf小于阈值则启动软中断解码
#define OBUF_SIZE           		(18*64*4L)   	   //pcm_buf_size每次解码输出18*64个点
#define APA_DEFAULT_SR      		(32000)      	   //apa初始化的采样率
#define MAX_SYS_VOL					(31)		  	   //最大音量等级
#define DEFUAL_SYS_VOL				(MAX_SYS_VOL)      //系统默认音量

struct _decode_info {
    cbuffer_t apa_cbuf;
    volatile u8 play_status;
    volatile u8 decode_status;
    SDFILE *decode_fp;
    u8 *ump3_decode_buf;
    audio_decoder_ops *ump3_ops;
    u8 init_ok;
};
static struct _decode_info decode_info = {
    .decode_fp = NULL,
    .ump3_decode_buf = NULL,
    .ump3_ops = NULL,
};
#define __this (&decode_info)

static u8 pcm_obuf[OBUF_SIZE];

//数字音量等级表
const u16 digital_vol_tab[MAX_SYS_VOL + 1] = {
    0,     93,   111,  132,  158,  189,  226,  270,   323,  386,   //9
    462,   552,  660,  789,  943,  1127, 1347, 1610,  1925, 2301,  //19
    2751,  3288, 3930, 4698, 5616, 6713, 8025, 9592, 11466, 15200, //29
    16000, 16384												   //31
};

//音频文件列表
const char *const tone_table[] = {
    TONE_NUM_0, 	   TONE_NUM_1,      TONE_NUM_2,      TONE_NUM_3,      TONE_NUM_4,
    TONE_NUM_5,        TONE_NUM_6,      TONE_NUM_7,      TONE_NUM_8,      TONE_NUM_9,
    TONE_ALARM, 	   TONE_AVERAGE,    TONE_BAI,        TONE_BASEWORLD,  TONE_BEGIN,
    TONE_CONTINUEHIGH, TONE_DIAN,       TONE_END,        TONE_ERROR,      TONE_HIGH,
    TONE_KP,		   TONE_LOW,        TONE_LOWPOWER,   TONE_MAIBO,      TONE_MMHG,
    TONE_NORMAL,	   TONE_NORMALHIGH, TONE_PLEASESEAT, TONE_REGISTER,   TONE_SHI,
    TONE_SHOUSUOYA,    TONE_SHUZHANGYA, TONE_THANKS,     TONE_ZHUYI,
};

/*
 * @brief 解码器解码输入函数
 * @param addr: 解码数据地址，buf: 解码数据存入buf，len：解码数据长度
 * @return 返回解码数据长度
 */
static int ump3_dec_input(void *priv, u32 addr, void *buf, int len, u8 type)
{
    fseek(__this->decode_fp, addr, SEEK_SET);
    return fread(__this->decode_fp, buf, len);
}

/*
 * @brief 解码器解码数据输出函数
 */
static u32 ump3_dec_output(void *priv, void *data, int len)
{
    return cbuf_write(&(__this->apa_cbuf), (u8 *)data, len);
}

/*
 * @brief APA写数和触发解码器解码函数
 * @param apa_buf: apa写数存入的buf指针，len: 写入数据长度
 */
__attribute__((noinline))
static int apa_isr_callback(void *priv, void *apa_buf, u32 len)
{
    u32 buf_len;

    memset(apa_buf, 0, len);

    if (__this->play_status == MAD_STOP) {
        return 0;
    }

    buf_len = __this->apa_cbuf.data_len;
    buf_len = buf_len >= len ? len : buf_len;
    cbuf_read(&(__this->apa_cbuf), apa_buf, buf_len);

    if (__this->apa_cbuf.data_len < DEC_THRESHOLD_VALUE) {
        if (__this->play_status == MAD_PLAY && (__this->decode_status == DEC_ING)) {
            bit_set_swi(DECODE_SOFT_ISR);
        }
    }

    apa_drv->vol_ctrl(apa_buf, buf_len);

    return 0;
}

/*
 * @brief 解码器中断回调，运行解码器
 */
___interrupt
static void decode_run(void)
{
    if (__this->decode_status == DEC_ING) {
        if (__this->ump3_ops->run(__this->ump3_decode_buf, 0)) {//0:正常播放 1:快进 2:快退
            __this->decode_status = DEC_END;
            sys_msg_event_notify(MSG_EVENT_DECODE_END, 0);
        }
    }
    bit_clr_swi(DECODE_SOFT_ISR);
}

/*
 * @brief 初始化解码器和APA函数
 */
__attribute__((noinline))
void decode_init(void)
{
    u8 ie_en;
    u8 vol;
    u32 ump3_dec_buf_size;
    APA_INF info;

    if (__this->init_ok) {
        return;
    }

    ie_en = 0;
    vol = DEFUAL_SYS_VOL;

    apa_drv->ioctrl((void *)&vol, APA_SET_MAX_VOL);
    apa_drv->ioctrl((void *)&vol, APA_SET_CUR_VOL);
    apa_drv->ioctrl((void *)digital_vol_tab, APA_REG_VOL_TAB);

    info.pwm_mode = APA_PWM_MODE2;
    info.pwm_clk = APA_CLK_240M;
    info.def_sr = APA_DEFAULT_SR;
    info.priv = NULL;
    info.apa_input = (apa_func)apa_isr_callback;
    info.apa_p_mode = APA_PWM_MODE;
    info.apa_n_mode = APA_PWM_MODE;
    info.dcc_en = 1;

    cbuf_init(&(__this->apa_cbuf), pcm_obuf, OBUF_SIZE);

    __this->play_status = MAD_STOP;

    request_irq(DECODE_SOFT_ISR, DECODE_SOFT_ISR_PRIORITY, (void *)decode_run, 0);

    apa_drv->open(&info);
    apa_drv->ioctrl((void *)&ie_en, APA_IE_CTL);
    apa_drv->analog_close();

    bit_clr_ie(DECODE_SOFT_ISR);

    __this->ump3_ops = get_ump3_ops();

    if (__this->ump3_decode_buf) {
        free(__this->ump3_decode_buf);
        __this->ump3_decode_buf = NULL;
    }

    ump3_dec_buf_size = __this->ump3_ops->need_dcbuf_size();
    __this->ump3_decode_buf = (u8 *)malloc(ump3_dec_buf_size);
    if (__this->ump3_decode_buf) {
        memset(__this->ump3_decode_buf, 0, ump3_dec_buf_size);
    } else {
        log_error("ump3 decode buf malloc failed!!!\n");
    }

    __this->init_ok = 1;
}

/*
 * @brief 解码器停止工作，释放资源
 */
void decode_uninit(void)
{
    apa_drv->close();

    unrequest_irq(DECODE_SOFT_ISR);

    if (__this->ump3_decode_buf) {
        free(__this->ump3_decode_buf);
        __this->ump3_decode_buf = NULL;
    }

    __this->init_ok = 0;
}

/*
 * @brief 暂停/启动 音频播放函数
 * @return 返回当前播放状态
 */
__attribute__((noinline))
u8 a_player_pause(void)
{
    u8 ie_en;
    u8 res;

    ie_en = 0;
    res = __this->play_status;

    if (__this->play_status != MAD_PAUSE && __this->play_status != MAD_PLAY) {
        return res;
    }

    if (__this->play_status == MAD_PAUSE) {
        ie_en = 1;
        bit_set_ie(DECODE_SOFT_ISR);
        __this->play_status = MAD_PLAY;
    } else if (__this->play_status == MAD_PLAY) {
        ie_en = 0;
        bit_clr_ie(DECODE_SOFT_ISR);
        __this->play_status = MAD_PAUSE;
    }

    apa_drv->ioctrl((void *)&ie_en, APA_IE_CTL);

    return res;
}

/*
 * @brief 结束音频播放，关闭播放器
 * @param wait: 1: 等待当前音频播放结束 0：不等待
 */
__attribute__((noinline))
void a_player_stop(u8 wait)
{
    u8 ie_en = 0;

    if (MAD_STOP == __this->play_status) {
        return;
    }

    if (wait && __this->play_status == MAD_PLAY) {
        while (__this->apa_cbuf.data_len != 0) {
            asm("nop");
            asm("nop");
            asm("nop");
        }
    }

    __this->play_status = MAD_STOP;

    apa_drv->ioctrl((void *)&ie_en, APA_IE_CTL);
    apa_drv->analog_close();

    bit_clr_ie(DECODE_SOFT_ISR);
}

/*
 * @brief 通过文件索引，播放音频文件
 * @param index: 音频文件索引
 * @return DEC_FAIL: 解码失败 DEC_SUCC: 解码成功
 */
__attribute__((noinline))
u8 a_player_tonebyindex(enum INDEX_TONE index)
{
    u8 ie_en = 1;
    u16 sample_rate;

    AUDIO_DECODE_PARA modevalue = {
        .mode = 1,
    };

    struct if_decoder_io ump3_dec_io = {
        .priv = NULL,
        .input = ump3_dec_input,
        .output = ump3_dec_output,
    };

    if (__this->ump3_ops == NULL) {
        log_error("decode not init ok!!!\n\n");
        return DEC_FAIL;
    }

    if (__this->play_status == MAD_PLAY) {
        a_player_stop(0);
    }

    if (__this->decode_fp) {
        fclose(__this->decode_fp);
        __this->decode_fp = NULL;
    }

    __this->decode_fp = fopen(tone_table[index], "r");
    if (__this->decode_fp == NULL) {
        log_error("open file %s err!\n", tone_table[index]);
        return DEC_FAIL;
    }
    log_info("tone index: %d, path: %s\n", index, tone_table[index]);

    __this->ump3_ops->open(__this->ump3_decode_buf, &ump3_dec_io, NULL);
    __this->ump3_ops->dec_confing(__this->ump3_decode_buf, SET_DECODE_MODE, &modevalue);
    if (__this->ump3_ops->format_check(__this->ump3_decode_buf)) {
        free(__this->ump3_decode_buf);
        log_error("ump3 format check failed!!!\n");
        return DEC_FAIL;
    }

    __this->decode_status = DEC_ING;
    __this->play_status = MAD_PLAY;

    sample_rate = (__this->ump3_ops->get_dec_inf(__this->ump3_decode_buf))->sr;
    apa_drv->ioctrl(&sample_rate, APA_SET_SR);

    cbuf_clear(&(__this->apa_cbuf));

    bit_set_ie(DECODE_SOFT_ISR);

    apa_drv->analog_open();
    apa_drv->ioctrl((void *)&ie_en, APA_IE_CTL);

    return DEC_SUCC;
}
