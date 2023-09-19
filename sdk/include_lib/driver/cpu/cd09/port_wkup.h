#ifndef _PORT_WKUP_H
#define _PORT_WKUP_H

#include "typedef.h"
/**
 * 注意：JL_WAKEUP 区别于PMU管理的唤醒。可理解为一个独立的模块使用。但在低功耗的情况下，中断无效。
 */

//cd09
/* IO唤醒源: 8个唤醒源:
 *    事件0~7: GP_ICH0~GP_ICH7 (任意io,两个ich映射到同一io组成双边沿)
 * */

#define PORT_WKUP_IRQ_PRIORITY  3//中断优先级，范围:0~7(低~高)

//无 int port_wkup_interrupt_init(u8 port, u8 edge, void (*cbfun)(u32, u32, u32));
//无 int port_wkup_interrupt_close(u8 port);
int port_ich_wkup_interrupt_init(u8 port, u8 edge, void (*cbfun)(u32, u32, u32));
int port_ich_wkup_interrupt_close(u8 port);


void port_irq_change_callback(u32 port, void (*cbfun)(u32, u32, u32));
void port_irq_change_en_state(u32 port, u8 wkup_en);//wkup_en:1:en,0:disable
void port_irq_change_edge_state(u32 port, u8 edge);
u8 port_irq_get_edge_state(u32 port);


#endif

