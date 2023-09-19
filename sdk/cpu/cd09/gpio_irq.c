#undef LOG_TAG_CONST
#define LOG_TAG     "[gpio]"
#define LOG_ERROR_ENABLE
//#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_DUMP_ENABLE
#include "debug.h"
#include "gpio.h"
#include "asm/clock.h"
#include "port_wkup.h"



/***************************irq code****************************/
//该功能需要ich通道,注意功能复用
//PORT_IRQ_ANYEDGE:最多4个io, 单边沿最多8个io
//单边沿与双边沿切换: 请先注销再注册
int gpio_irq_config(enum gpio_port port, const struct gpio_irq_config_st *config)//pa,pc,pd,usb
{
    u32 portx = port * IO_GROUP_NUM;
    u8 trigger_edge = 0;
    for (u8 i = 0; i < IO_GROUP_NUM; i++) {
        if (config->pin & BIT(i)) {
            //注销io
            log_info("old ich_use_flag:0x%08x", gpio_get_ich_use_flag());
            if (config->irq_edge == PORT_IRQ_DISABLE) {
                int res = port_ich_wkup_interrupt_close(portx + i);
                if (res < 0) {
                    log_error("port_irq_interrupt_uninit error!\n");
                }
            } else if (config->irq_edge == PORT_IRQ_EDGE_RISE) {
                port_ich_wkup_interrupt_init(portx + i, 0, config->callback);
            } else if (config->irq_edge == PORT_IRQ_EDGE_FALL) {
                port_ich_wkup_interrupt_init(portx + i, 1, config->callback);
            } else if (config->irq_edge == PORT_IRQ_ANYEDGE) {
                port_ich_wkup_interrupt_init(portx + i, 0, config->callback);
                port_ich_wkup_interrupt_init(portx + i, 1, config->callback);
            }
            log_info("new ich_use_flag:0x%08x", gpio_get_ich_use_flag());
        }
    }
    return 0;
}
int gpio_irq_set_callback(enum gpio_port port, u32 pin, gpio_irq_callback_p callback)
{
    u32 portx = port * IO_GROUP_NUM;
    for (u8 i = 0; i < IO_GROUP_NUM; i++) {
        if (pin & BIT(i)) {
            port_irq_change_callback(portx + i, callback);
        }
    }
    return 0;
}
int gpio_irq_enable(enum gpio_port port, u32 pin)
{
    u32 portx = port * IO_GROUP_NUM;
    for (u8 i = 0; i < IO_GROUP_NUM; i++) {
        if (pin & BIT(i)) {
            port_irq_change_en_state(portx + i, 1);//wkup_en:1:en,0:disable
        }
    }
    return 0;
}
int gpio_irq_disable(enum gpio_port port, u32 pin)
{
    u32 portx = port * IO_GROUP_NUM;
    for (u8 i = 0; i < IO_GROUP_NUM; i++) {
        if (pin & BIT(i)) {
            port_irq_change_en_state(portx + i, 0);//wkup_en:1:en,0:disable
        }
    }
    return 0;
}

//只有注册单边沿触发才能调用该函数
//单边沿与双边沿切换: 请先注销再注册
int gpio_irq_set_edge(enum gpio_port port, u32 pin, enum gpio_irq_edge irq_edge)//只有注册单边沿触发才能调用该函数
{
    u32 portx = port * IO_GROUP_NUM;
    for (u8 i = 0; i < IO_GROUP_NUM; i++) {
        if (pin & BIT(i)) {
            if (irq_edge == PORT_IRQ_EDGE_RISE) {
                port_irq_change_edge_state(portx + i, 0);
            } else if (irq_edge == PORT_IRQ_EDGE_FALL) {
                port_irq_change_edge_state(portx + i, 1);
            }
        }
    }
    return 0;
}
// pin:只能带入1个io
enum gpio_irq_edge gpio_irq_get_edge(enum gpio_port port, u32 pin)
{
    ASSERT(!(pin & (pin - 1)), "%s():Parameter pin error!It must be one io!", __func__);
    u8 edge_ret = 0;
    u32 portx = port * IO_GROUP_NUM;
    for (u8 i = 0; i < IO_GROUP_NUM; i++) {
        if (pin & BIT(i)) {
            edge_ret = port_irq_get_edge_state(portx + i);
            /* log_info("port%c:%d,edge:%d", port + 'a', i, edge_ret); */
            return edge_ret;//return 第一个io
        }
    }
    return edge_ret;//return 最后一个io
}
/***************************port irq function test code****************************/
#if 0

void wdt_clear();
/*{{{*/
void gpio_irq_callback_p_test1(enum gpio_port port, u32 pin, enum gpio_irq_edge edge)
{
    JL_PORTA->OUT ^= BIT(7); //test io
    printf("port%d.%d:%d-cb1\n", port, pin, edge);
    JL_PORTA->OUT ^= BIT(7); //test io
}
void gpio_irq_callback_p_test2(enum gpio_port port, u32 pin, enum gpio_irq_edge edge)
{
    JL_PORTA->OUT ^= BIT(7); //test io
    printf("port%d.%d:%d-cb2\n", port, pin, edge);
    JL_PORTA->OUT ^= BIT(7); //test io
}

//PORTA,PA0,PA2,PA3设置为打开10k上拉，关闭下拉，下降沿触发中断，
struct gpio_irq_config_st gpio_irq_config_test = {
    .pin = PORT_PIN_1 | PORT_PIN_2 | PORT_PIN_3,
    .irq_edge = PORT_IRQ_EDGE_RISE,//PORT_IRQ_ANYEDGE
    .callback = gpio_irq_callback_p_test1,
};
struct gpio_irq_config_st gpio_irq_config_test2 = {
    .pin = PORT_PIN_1,
    .irq_edge = PORT_IRQ_EDGE_FALL,//PORT_IRQ_ANYEDGE
    .callback = gpio_irq_callback_p_test2,
};

void gpio_irq_test()
{
    //pwm
    printf("*****************port irq test*******************\n");
    JL_PORTA->OUT &= ~BIT(7); //test io
    JL_PORTA->DIR &= ~BIT(7); //
    gpio_irq_config(PORTA, &gpio_irq_config_test);
    gpio_irq_get_edge(PORTA, 0x0005);
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    gpio_irq_config(PORTA, &gpio_irq_config_test2);
    gpio_irq_get_edge(PORTA, 0x0005);
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    gpio_irq_config_test2.irq_edge = PORT_IRQ_DISABLE;
    gpio_irq_config(PORTA, &gpio_irq_config_test2);
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    gpio_irq_config_test2.irq_edge = PORT_IRQ_EDGE_FALL;
    gpio_irq_config(PORTA, &gpio_irq_config_test2);

    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    gpio_irq_set_callback(PORTA, 0x0005, gpio_irq_callback_p_test2);
    gpio_irq_disable(PORTA, 0x0005);
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    gpio_irq_enable(PORTA, 0x0005);

    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    gpio_irq_set_edge(PORTA, 0x0005, PORT_IRQ_EDGE_RISE); //只有注册单边沿触发才能调用该函数
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();

    gpio_irq_set_edge(PORTA, 0x0005, PORT_IRQ_EDGE_FALL); //只有注册单边沿触发才能调用该函数
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    gpio_irq_config_test2.irq_edge = PORT_IRQ_DISABLE;
    gpio_irq_config(PORTA, &gpio_irq_config_test2);
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();

    gpio_irq_config_test.irq_edge = PORT_IRQ_DISABLE;
    gpio_irq_config(PORTA, &gpio_irq_config_test);
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();

    gpio_irq_config_test.irq_edge = PORT_IRQ_ANYEDGE;
    gpio_irq_config(PORTA, &gpio_irq_config_test);
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();
    mdelay(1000);
    wdt_clear();

    gpio_irq_config_test.irq_edge = PORT_IRQ_DISABLE;
    gpio_irq_config(PORTA, &gpio_irq_config_test);
}/*}}}*/
#endif

