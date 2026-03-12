#ifndef  __USER_UART_H__
#define  __USER_UART_H__


#include "typedef.h"




u8 *get_ut_device_buf_p(void);

u32 get_ut_device_rxlen(void);

void ut_device_tx_data(u8 *buf, u32 len);

void ut_device_mode(const char *ut_tx, const char *ut_rx, u32 baud);

void ut_device_mode_close(void);


#endif


