#include "sin_generator/sin_generator.h"
#include "system/timer.h"
#include "asm/hadc.h"

u16 temp_timer;

void sin_generatore_test_timer_callbalk(void *priv)
{
    static u8 sin_f = 0;
    if (sin_f > SIN_GENERATOR_150K) {
        sin_f = 0;
    }
    sin_generator_start(sin_f);
    sin_f++;
}

//不同频率正弦波输出测试demo
void sin_generatore_test_demo_start(void)
{
    printf("\n***** SIN GENERATOR module test begin *****\n");
    if (!temp_timer) {
        hadc_avddcp_config(1, AVDDCP_MODE_SEL_NORMAL, AVDDCP_VOL_SEL_3P60);
        hadc_avddr_config(1, AVDDR_VOL_SEL_3P0);
        hadc_avbg_config(1, 1, 1);
        hadc_avcm_config(1, 1);
        sin_generatore_test_timer_callbalk(NULL);
        temp_timer = sys_timer_add(NULL, sin_generatore_test_timer_callbalk, 3000);
    }
}

void sin_generatore_test_demo_stop(void)
{
    sys_timer_del(temp_timer);
    temp_timer = 0;
    sin_generator_close();
    hadc_avddcp_config(0, AVDDCP_MODE_SEL_NORMAL, AVDDCP_VOL_SEL_3P60);
    hadc_avddr_config(0, AVDDR_VOL_SEL_3P0);
    hadc_avbg_config(0, 0, 0);
    hadc_avcm_config(0, 0);
    printf("\n***** SIN GENERATOR module test end *****\n");
}


