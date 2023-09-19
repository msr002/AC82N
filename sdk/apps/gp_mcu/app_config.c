/*********************************************************************************************
    *   Filename        : log_config.c
    *   Description     : Optimized Code & RAM (编译优化Log配置)
    *   Author          : Bingquan
    *   Email           : caibingquan@zh-jieli.com
    *   Last modifiled  : 2019-03-18 14:45
    *   Copyright:(c)JIELI  2011-2019  @ , All Rights Reserved.
*********************************************************************************************/
#include "system/includes.h"
#include "app_config.h"

#ifdef CONFIG_DEBUG_ENABLE
#define LOG_DEBUG_EN            1
#else
#define LOG_DEBUG_EN            0
#endif
#define CONFIG_DEBUG_EN(x)      (x & LOG_DEBUG_EN)

//异常中断，asser打印开启
#ifdef CONFIG_RELEASE_ENABLE
const int config_asser          = 0;
#else
const int config_asser          = 1;
#endif

//中断优先级设置0 ~7
const u8 IRQ_TICK_TMR_PRIORITY  = 1;
const u8 IRQ_TIME0_PRIORITY     = 0;
const u8 IRQ_TIME1_PRIORITY     = 1;
const u8 IRQ_TIME2_PRIORITY     = 0;
const u8 IRQ_UART0_PRIORITY     = 0;
const u8 IRQ_UART1_PRIORITY     = 0;
const u8 IRQ_UART2_PRIORITY     = 0;
const u8 IRQ_SPI0_PRIORITY      = 0;
const u8 IRQ_SPI1_PRIORITY      = 3;
const u8 IRQ_IIC0_PRIORITY      = 0;
const u8 IRQ_IIC1_PRIORITY      = 0;
const u8 IRQ_PORT_PRIORITY      = 0;
const u8 IRQ_SARADC_PRIORITY    = 0;
const u8 IRQ_GPC_PRIORITY       = 0;
const u8 IRQ_USB_SOF_PRIORITY   = 3;
const u8 IRQ_USB_CTRL_PRIORITY  = 3;
const u8 IRQ_TIME3_PRIORITY     = 0;
const u8 IRQ_MCPWM_TMR_PRIORITY = 0;
const u8 IRQ_PMU_SOFT_PRIORITY  = 0;
const u8 IRQ_PMU_TIMER0_PRIORITY = 0;
const u8 IRQ_PMU_TIMER1_PRIORITY = 0;
const u8 IRQ_QDEC_PRIORITY      = 0;
const u8 IRQ_PAP_PRIORITY       = 0;
const u8 IRQ_LCD_PRIORITY       = 0;
const u8 IRQ_MCPWM_CHX_PRIORITY = 0;
const u8 IRQ_DMA_GEN0_PRIORITY  = 0;
const u8 IRQ_DMA_GEN1_PRIORITY  = 0;
const u8 IRQ_DMA0_PRIORITY      = 0;
const u8 IRQ_DMA1_PRIORITY      = 0;
const u8 IRQ_AUDIO_PRIORITY     = 6;
const u8 IRQ_APA_PRIORITY       = 6;
const u8 IRQ_HADC_PRIORITY      = 0;
const u8 IRQ_SOFT0_PRIORITY     = 0;
const u8 IRQ_SOFT1_PRIORITY     = 0;
const u8 IRQ_SOFT2_PRIORITY     = 0;
const u8 IRQ_SOFT3_PRIORITY     = 0;

const int vm_max_page_align_size_config   = TCFG_VM_SIZE * 1024L; //page对齐vm管理空间最大值配置
const int vm_max_sector_align_size_config = TCFG_VM_SIZE * 1024L; //sector对齐vm管理空间最大值配置

//printf 是否支持 %f，打印浮点数
const int printf_support_float = 1;

const char log_tag_const_v_OFF AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_OFF AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_OFF AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_OFF AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_w_OFF AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_e_OFF AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);

const char log_tag_const_v_ON AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_d_ON AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_c_ON AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_i_ON AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_ON AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_ON AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_SETUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_d_SETUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_c_SETUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_i_SETUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_SETUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_SETUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_APP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_d_APP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_c_APP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_i_APP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_APP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_APP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_LCD AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_LCD AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_LCD AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_LCD AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_LCD AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_LCD AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_EVENT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_EVENT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_EVENT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_EVENT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_w_EVENT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_EVENT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_CLOCK AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_CLOCK AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_CLOCK AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_CLOCK AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_w_CLOCK AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_CLOCK AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_LRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_LRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_LRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_LRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_w_LRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_LRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_LP_TIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_LP_TIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_LP_TIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_LP_TIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_w_LP_TIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_LP_TIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);


const char log_tag_const_v_PMU AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_PMU AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_PMU AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_PMU AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_PMU AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_PMU AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_ICACHE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_ICACHE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_ICACHE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_ICACHE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_ICACHE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_ICACHE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_DEBUG AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_DEBUG AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_DEBUG AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_DEBUG AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_DEBUG AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_DEBUG AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_KEY AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_KEY AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_KEY AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_KEY AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_w_KEY AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_KEY AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_VM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_VM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_VM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_VM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_VM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_VM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_SPI AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_SPI AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_SPI AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_SPI AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_SPI AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_SPI AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_USB AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_USB AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_USB AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_USB AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_USB AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_USB AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_WKUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_WKUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_WKUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_WKUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_WKUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_WKUP AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_HADC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_HADC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_HADC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_HADC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_HADC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_HADC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_TMR AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_TMR AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_TMR AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_TMR AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_w_TMR AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_TMR AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_MM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_MM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_MM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_MM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_MM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_MM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_SDFILE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_SDFILE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_SDFILE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_SDFILE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_SDFILE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_SDFILE AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_RDEC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_RDEC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_RDEC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_RDEC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_RDEC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_RDEC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_GPTIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_GPTIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_GPTIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_GPTIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_GPTIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_GPTIMER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_MCPWM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_MCPWM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_MCPWM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_MCPWM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_MCPWM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_MCPWM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);

const char log_tag_const_v_IRFLT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_d_IRFLT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_c_IRFLT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(FALSE);
const char log_tag_const_i_IRFLT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_w_IRFLT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
const char log_tag_const_e_IRFLT AT(.LOG_TAG_CONST) = CONFIG_DEBUG_EN(TRUE);
