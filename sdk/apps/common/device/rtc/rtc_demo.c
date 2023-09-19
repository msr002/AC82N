#include "asm/power/rtc.h"
#include "timer.h"
#include "asm/power_interface.h"


void set_rtc_default_time(struct sys_time *t)
{
    t->year  = 2023;
    t->month = 1;
    t->day   = 31;
    t->hour  = 23;
    t->min   = 59;
    t->sec   = 55;
}


static u8 is_alm_wakeup = 0;
void alm_wakeup_fun(void)
{
    /*write your code here*/
    is_alm_wakeup = 1;
    printf("alarm ring di~di~di~\n");
}

struct rtc_config rtc_test = {
    .rtc_clk    = CLK_SEL_LRC,
    .rtc_sel    = VIR_RTC,
    .alm_en     = 1,
    .cbfun      = alm_wakeup_fun,
    .timer_wkup_en = 1,
};

struct sys_time alm_read_test = {0};
struct sys_time rtc_read_test = {0};


struct sys_time alm_time_test = {
    .year  = 2023,
    .month = 2,
    .day   = 1,
    .hour  = 0,
    .min   = 0,
    .sec   = 5,
};

struct sys_time rtc_time_test = {
    .year  = 2023,
    .month = 1,
    .day   = 31,
    .hour  = 23,
    .min   = 59,
    .sec   = 55,
};



void rtc_key_test(void)
{
    static u8 read_rtc_num = 0;

    JL_PORTA->DIR |=  BIT(1);
    JL_PORTA->PU0 |=  BIT(1);
    JL_PORTA->PU1 &= ~BIT(1);
    JL_PORTA->DIE |=  BIT(1);
    if (!(JL_PORTA->IN & BIT(1))) {
        set_time_wakeup_soff(CLK_SEL_LRC, 1);
        power_set_soft_poweroff();
    }


    read_rtc_num++;
    if (read_rtc_num >= 100) {
        read_rtc_num = 0;
        rtc_read_time(&rtc_read_test);
        printf("rtc_sys_time: %d-%d-%d %d:%d:%d\n",
               rtc_read_test.year,
               rtc_read_test.month,
               rtc_read_test.day,
               rtc_read_test.hour,
               rtc_read_test.min,
               rtc_read_test.sec);
    }

    if (is_alm_wakeup) {
        rtc_time_test.month++;
        if (rtc_time_test.month > 12) {
            rtc_time_test.month = 1;
            rtc_time_test.year ++;
        }
        rtc_time_test.day = get_day_of_month(rtc_time_test.year, rtc_time_test.month);
        rtc_write_time(&rtc_time_test);

        alm_time_test.year = rtc_time_test.year;
        alm_time_test.month = rtc_time_test.month + 1;
        if (alm_time_test.month > 12) {
            alm_time_test.year++;
            alm_time_test.month = 1;
        }
        rtc_write_alarm(&alm_time_test);
        is_alm_wakeup = 0;
    }

}

void usr_rtc_test(void)
{
    rtc_dev_init(&rtc_test);
    printf("rtc_dev_init:\n");
    rtc_debug_dump();
    printf("---------------\n");
    /* rtc_write_time(&rtc_time_test);    */
    rtc_read_time(&rtc_read_test);
    printf("rtc_sys_time: %d-%d-%d %d:%d:%d\n",
           rtc_read_test.year,
           rtc_read_test.month,
           rtc_read_test.day,
           rtc_read_test.hour,
           rtc_read_test.min,
           rtc_read_test.sec);
    printf("---------------\n");
    rtc_write_alarm(&alm_time_test);
    rtc_read_alarm(&alm_read_test);
    printf("alm_sys_time: %d-%d-%d %d:%d:%d\n",
           alm_time_test.year,
           alm_time_test.month,
           alm_time_test.day,
           alm_time_test.hour,
           alm_time_test.min,
           alm_time_test.sec);
    printf("---------------\n");
    sys_timer_add(NULL, (void *)rtc_key_test, 10);

}


