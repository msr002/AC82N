#include "asm/rdec_soft.h"
#include "gpio.h"
#include "malloc.h"
#include "app_config.h"
#include "gptimer.h"

#define LOG_TAG_CONST   RDEC
#define LOG_TAG         "[RDEC_SOFT]"
#include "debug.h"

#define RDEC_SOFT_TEST_ENABLE 0 //测试使能

static struct rdec_soft_config *rdec_cfg_info[TIMER_MAX_NUM] = {NULL};
static u8 last_edge;

static void rdec_soft_cfg_dump(struct rdec_soft_config *cfg)
{
    log_info("func:%s, line:%d\n", __func__, __LINE__);
    log_info("cfg->tid: %d\n", cfg->tid);
    log_info("cfg->rdec_a: 0x%x\n", cfg->rdec_a);
    log_info("cfg->rdec_b: 0x%x\n", cfg->rdec_b);
    log_info("cfg->mode: %d\n", cfg->mode);
}

static void rdec_timer_cb(int tid)
{
    u32 rdec_a = rdec_cfg_info[tid]->rdec_a;
    u32 rdec_b = rdec_cfg_info[tid]->rdec_b;
    int rdec_cnt = rdec_cfg_info[tid]->cnt;
    int rdec_dir = rdec_cfg_info[tid]->dir;
    u32 filter_us = rdec_cfg_info[tid]->filter;
    u8 timer_mode = gptimer_get_work_mode(tid);
    u8 rdec_mode = rdec_cfg_info[tid]->mode;

    switch (rdec_mode) {
    case RDEC_PHASE_1:
        if (timer_mode == GPTIMER_MODE_TIMER) {
            if (gpio_read(rdec_a) == last_edge) { //无效
                if (last_edge) {
                    gptimer_set_capture_edge_type(tid, GPTIMER_CAPTRUE_EDGE_FAILL);
                } else {
                    gptimer_set_capture_edge_type(tid, GPTIMER_CAPTRUE_EDGE_RISE);
                }
            } else {
                if (gpio_read(rdec_b) ^ last_edge) {
                    rdec_dir = -1;
                } else {
                    rdec_dir = 1;
                }
                if (last_edge) {
                    while (gpio_read(rdec_b));
                    gptimer_set_capture_edge_type(tid, GPTIMER_CAPTRUE_EDGE_RISE);
                } else {
                    while (!gpio_read(rdec_b));
                    gptimer_set_capture_edge_type(tid, GPTIMER_CAPTRUE_EDGE_FAILL);
                }
                rdec_cnt += rdec_dir;
                rdec_cfg_info[tid]->dir = rdec_dir;
                rdec_cfg_info[tid]->cnt = rdec_cnt;
            }
        } else if (timer_mode == GPTIMER_CAPTRUE_EDGE_RISE) {
            last_edge = 0;
            gptimer_set_resolution(tid, filter_us);
            gptimer_set_work_mode(tid, GPTIMER_MODE_TIMER);
        } else if (timer_mode == GPTIMER_CAPTRUE_EDGE_FAILL) {
            last_edge = 1;
            gptimer_set_resolution(tid, filter_us);
            gptimer_set_work_mode(tid, GPTIMER_MODE_TIMER);
        }
        break;
    case RDEC_PHASE_2:
        if (timer_mode == GPTIMER_MODE_TIMER) {
            if (gpio_read(rdec_a)) { //无效
                gptimer_set_capture_edge_type(tid, GPTIMER_CAPTRUE_EDGE_FAILL);
            } else {
                if (gpio_read(rdec_b)) {
                    rdec_dir = -1;
                } else {
                    rdec_dir = 1;
                }
                rdec_cfg_info[tid]->dir = rdec_dir;
                gptimer_set_capture_edge_type(tid, GPTIMER_CAPTRUE_EDGE_RISE);
            }
        } else if (timer_mode == GPTIMER_CAPTRUE_EDGE_RISE) {
            rdec_cnt += rdec_dir;
            rdec_cfg_info[tid]->cnt = rdec_cnt;
            gptimer_set_capture_edge_type(tid, GPTIMER_CAPTRUE_EDGE_FAILL);
        } else if (timer_mode == GPTIMER_CAPTRUE_EDGE_FAILL) {
            gptimer_set_resolution(tid, filter_us);
            gptimer_set_work_mode(tid, GPTIMER_MODE_TIMER);
        }
        break;
    default:
        break;
    }
}

static void rdec_timer0_callback()
{
    rdec_timer_cb(0);
}
static void rdec_timer1_callback()
{
    rdec_timer_cb(1);
}
static void rdec_timer2_callback()
{
    rdec_timer_cb(2);
}
static void rdec_timer3_callback()
{
    rdec_timer_cb(3);
}
static void (*rdec_timer_cb_table[])(int tid) = {
    rdec_timer0_callback,
    rdec_timer1_callback,
    rdec_timer2_callback,
    rdec_timer3_callback,
};
int rdec_soft_init(struct rdec_soft_config *cfg)
{
    log_info("func:%s, line:%d\n", __func__, __LINE__);

    struct gptimer_capture_config capture_config;
    capture_config.port = (cfg->rdec_a / 16);
    capture_config.pin = (cfg->rdec_a % 16);
    capture_config.edge_type = GPTIMER_CAPTRUE_EDGE_FAILL; //先默认下降沿触发，start根据情况设置
    capture_config.filter = 0;
    capture_config.irq_cb = NULL; //确认tid后再设置回调函数
    capture_config.tid = cfg->tid;
    capture_config.irq_priority = cfg->priority;
    capture_config.tid = gptimer_capture_init(&capture_config);
    int tid = capture_config.tid;
    gptimer_set_irq_callback(tid, rdec_timer_cb_table[tid]);

    ASSERT(rdec_cfg_info[tid] == NULL, "%s()\n", __func__);
    rdec_cfg_info[tid] = (struct rdec_soft_config *)malloc(sizeof(struct rdec_soft_config));
    ASSERT(rdec_cfg_info[tid] != NULL, "%s()\n", __func__);
    memset(rdec_cfg_info[tid], 0, sizeof(struct rdec_soft_config));
    memcpy(rdec_cfg_info[tid], cfg, sizeof(struct rdec_soft_config));
    rdec_cfg_info[tid]->tid = tid;
    rdec_soft_cfg_dump(rdec_cfg_info[tid]);

    u32 rdec_a = rdec_cfg_info[tid]->rdec_a;
    if (rdec_a != NO_CONFIG_PORT) {
        gpio_set_mode(IO_PORT_SPILT(rdec_a), PORT_INPUT_PULLUP_10K);
    }
    u32 rdec_b = rdec_cfg_info[tid]->rdec_b;
    if (rdec_b != NO_CONFIG_PORT) {
        gpio_set_mode(IO_PORT_SPILT(rdec_b), PORT_INPUT_PULLUP_10K);
    }

    return tid;
}

void rdec_soft_deinit(int id)
{
    log_info("func:%s, line:%d\n", __func__, __LINE__);
    int tid = id;
    if (rdec_cfg_info[tid] == NULL) {
        log_info("func:%s, line:%d\n", __func__, __LINE__);
        return;
    }
    gptimer_deinit(tid);
    u32 rdec_a = rdec_cfg_info[tid]->rdec_a;
    memset(rdec_cfg_info[tid], 0, sizeof(struct rdec_soft_config));
    free(rdec_cfg_info[tid]);
    rdec_cfg_info[tid] = NULL;
}

void rdec_soft_start(int id)
{
    log_info("func:%s, line:%d\n", __func__, __LINE__);
    int tid = id;
    if (rdec_cfg_info[tid] == NULL) {
        log_info("func:%s, line:%d\n", __func__, __LINE__);
        return;
    }
    u8 mode = rdec_cfg_info[tid]->mode;
    u32 rdec_a = rdec_cfg_info[tid]->rdec_a;
    u32 rdec_b = rdec_cfg_info[tid]->rdec_b;
    if (mode == RDEC_PHASE_2) {
        gptimer_set_capture_edge_type(tid, GPTIMER_CAPTRUE_EDGE_FAILL);
    } else if (mode == RDEC_PHASE_1) {
        if ((gpio_read(rdec_a) == 1) && (gpio_read(rdec_a) == 1)) {
            gptimer_set_capture_edge_type(tid, GPTIMER_CAPTRUE_EDGE_FAILL);
        } else {
            gptimer_set_capture_edge_type(tid, GPTIMER_CAPTRUE_EDGE_RISE);
        }
    } else {
        log_info("rdec_cfg_mode error!\n");
    }
    gptimer_start(tid);
}
void rdec_soft_pause(int id)
{
    log_info("func:%s, line:%d\n", __func__, __LINE__);
    int tid = id;
    if (rdec_cfg_info[tid] == NULL) {
        log_info("func:%s, line:%d\n", __func__, __LINE__);
        return;
    }
    gptimer_pause(tid);
}

void rdec_soft_rsume(int id)
{
    log_info("func:%s, line:%d\n", __func__, __LINE__);
    int tid = id;
    if (rdec_cfg_info[tid] == NULL) {
        log_info("func:%s, line:%d\n", __func__, __LINE__);
        return;
    }
    rdec_soft_start(id);
}

int rdec_soft_get_value(int id)
{
    int tid = id;
    if (rdec_cfg_info[tid] == NULL) {
        log_info("func:%s, line:%d\n", __func__, __LINE__);
        return 0;
    }
    int ret = rdec_cfg_info[tid]->cnt;
    rdec_cfg_info[tid]->cnt = 0;
    return ret;
}



#if RDEC_SOFT_TEST_ENABLE
#include "timer.h"
static int rdec_soft_id;
static void timer_test_func()
{
    putchar('t');
    int value = rdec_soft_get_value(rdec_soft_id);
    if (value != 0) {
        log_info("( %d )\n", value);
    }
}
void rdec_soft_test_func()
{
    log_info("func:%s, line:%d\n", __func__, __LINE__);

    struct rdec_soft_config rdec_soft_cfg;
    rdec_soft_cfg.tid  = -1; //指定一个硬件timer使用，内部分配填-1
    rdec_soft_cfg.priority  = 1; //优先级默认给1
    rdec_soft_cfg.filter  = 1000; //滤波参数设置 1000us
    rdec_soft_cfg.rdec_a  = IO_PORTA_10; //编码器A相
    rdec_soft_cfg.rdec_b  = IO_PORTA_11; //编码器B相
    rdec_soft_cfg.mode = RDEC_PHASE_1; //编码器模式
    rdec_soft_cfg.cnt  = 0; //计数值清0

    rdec_soft_id =  rdec_soft_init(&rdec_soft_cfg);
    /* rdec_soft_deinit(rdec_soft_id); */
    rdec_soft_start(rdec_soft_id);

    sys_timer_add(NULL, timer_test_func, 100); //测试用，定时读取rdec值
    /* usr_timer_add(NULL, timer_test_func, 100, 1); //测试用，定时读取rdec值 */
    /* JL_PORTA->DIR &= ~BIT(12); */
    /* JL_PORTA->OUT &= ~BIT(12); */
}
#endif

