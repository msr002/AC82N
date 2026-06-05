#include "rtc/rtc_dev.h"
#include "timer.h"
#include "asm/power_interface.h"

struct sys_time temp;
u16 dump_timer;

void alm_ring_fun(const struct rtc_event_t *ev)
{
    if (ev->event & BIT(RTC_ALARM_EVENT)) {
        printf("\nalarm_wakeup_event\n");
    }
}

void rtc_time_test_dump(void)
{
    rtc_read_time(&temp);
    printf("rtc_sys_time: %d-%d-%d %d:%d:%d\n", temp.year, temp.month, temp.day, temp.hour, temp.min, temp.sec);
    rtc_read_alarm(&temp);                  //读当前alarm时间
    printf("rtc_rtc_read_alarm: %d-%d-%d %d:%d:%d\n", temp.year, temp.month, temp.day, temp.hour, temp.min, temp.sec);


}

/**
 * @brief RTC溢出标志，用于记录当前唤醒是否由于RTC溢出产生
 */
static u8 rtc_overflow_flag = 0;

/**
 * @brief RTC溢出时的回调函数
 * @note  当RTC发生溢出时会调用此函数，用于询问系统是否需要跳过自动关机流程。
 *        返回值决定RTC模块的行为：
 *        - 返回0：RTC初始化时检测到溢出会直接调用软关机接口关机(和1.2.4版本一致)
 *        - 返回1：跳过RTC内部的关机流程，由应用层决定合适的关机时机
 * @return u32 返回0或1
 */
u32 rtc_overflow_callback(void)
{
    // 设置溢出标志
    rtc_overflow_flag = 1;
    return 1;
}

void rtc_test_demo_start(void)
{
    struct sys_time def_sys_time_t = {
        .year = 2026,
        .month = 4,
        .day = 1,
        .hour = 0,
        .min = 0,
        .sec = 0,
    };

    struct rtc_dev_platform_data rtc_config_t = {
        .default_sys_time = &def_sys_time_t,
        .cbfun = alm_ring_fun,
    };

    // 设置RTC溢出回调函数为 rtc_overflow_callback,必须在rtc_init前调用才有用。不注册该接口则RTC溢出后内部直接关机
    rtc_set_overflow_callback(rtc_overflow_callback);
    rtc_init(&rtc_config_t);

    if (rtc_overflow_flag) {
        //rtc溢出,应用层可关机(不强制在此处调用),亦可不关机
        sys_softoff();
    }

    printf("---------------\n");
    printf("\nrtc_dev_init\n");
    rtc_read_time(&temp);
    printf("rtc_default_sys_time: %d-%d-%d %d:%d:%d\n", temp.year, temp.month, temp.day, temp.hour, temp.min, temp.sec);

    datetime_add_seconds(&temp, 55);
    rtc_alarm_switch(1);
    rtc_write_alarm(&temp);
    rtc_read_alarm(&temp);
    printf("rtc_default_alarm: %d-%d-%d %d:%d:%d\n", temp.year, temp.month, temp.day, temp.hour, temp.min, temp.sec);
    printf("---------------\n");

    dump_timer = usr_timer_add(NULL, (void *)rtc_time_test_dump, 1000, 0);
}

void rtc_reset_alarm_presoftoff_test(void)
{
    if (!dump_timer) {
        return;
    }
    // softoff前设置闹钟
    rtc_read_time(&temp);
    if (temp.sec < 55) {
        temp.sec += 5;
    } else {
        temp.min += 1;
        temp.sec -= 55;
    }
    rtc_alarm_switch(1);
    rtc_write_alarm(&temp);

    // 休眠 等待闹钟唤醒
    /* sys_softoff(); */
}

void rtc_test_demo_close(void)
{
    if (dump_timer) {
        usr_timer_del(dump_timer);
        dump_timer = 0;
    }
    rtc_dev_deinit();
}
