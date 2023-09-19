#ifndef _SIN_GENERATOR_H_
#define _SIN_GENERATOR_H_

#include "typedef.h"

enum sin_source {
    SIN_GENERATOR_20K,
    SIN_GENERATOR_30K,
    SIN_GENERATOR_40K,
    SIN_GENERATOR_50K,
    SIN_GENERATOR_100K,
    SIN_GENERATOR_150K,
};

/*
 * @brief 关闭正弦信号发生器，关闭DAC
 */
void sin_generator_close(void);

/*
 * @brief 启动正弦信号发生器，启动DAC
 * @param enum sin_source sin: 正弦激励信号源频率
 */
void sin_generator_start(enum sin_source sin);

#endif
