#ifndef __RDEC_SOFT_H__
#define __RDEC_SOFT_H__

#include "typedef.h"

typedef enum {
    RDEC_PHASE_1, //半码
    RDEC_PHASE_2, //全码
} rdec_mode;

struct rdec_soft_config {
    int tid; //使用的timer
    u8 priority; //timer的优先级配置
    u32 filter; //滤波参数 单位:us
    u32 rdec_a; //编码器A相
    u32 rdec_b; //编码器B相
    rdec_mode mode; //编码器模式
    int cnt; //计数值
    int dir; //方向
};

int rdec_soft_init(struct rdec_soft_config *cfg);
void rdec_soft_deinit(int id);
void rdec_soft_start(int id);
void rdec_soft_pause(int id);
void rdec_soft_rsume(int id);
int rdec_soft_get_value(int id);

#endif


