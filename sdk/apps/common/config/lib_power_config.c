#include "app_config.h"
#include "rtc/rtc_dev.h"

#if (TCFG_APP_RTC_EN)
const bool control_rtc_enable = 1;
#else
const bool control_rtc_enable = 0;
#endif

#if (TCFG_APP_RTC_CLK_SEL == CLK_SEL_LRC)
const u32 control_rtc_clk_sel = CLK_SEL_LRC;
#else
const u32 control_rtc_clk_sel = CLK_SEL_32K;
#endif

