#ifndef __USB_API_H__
#define __USB_API_H__

#include "typedef.h"
#include "usb_std_class_def.h"
#include "usb_common_def.h"

typedef u8 usb_dev;

typedef struct _UPDATE_UDISK {
    union {
        struct {
            u8 rx_ldo_trim;
            u8 tx_ldo_trim;
        } param;
        u8 buf[32];
    } u;
} UPDATE_UDISK;

//不使用结构体，以便不同芯片可以传不同的参数：
//即流式参数 parm[0], parm[1], ...
void usb_private_param_config(u8 *parm, u32 parm_len);

/*
 * -----------------------------------------------------------------------------
 *                                 HOST API
 * -----------------------------------------------------------------------------
 */
u32 usb_host_mount(const usb_dev id, u32 retry, u32 reset_delay, u32 mount_timeout);
int usb_stor_init();
int usb_read_udisk(u8 *buf, u32 sector);



/*
 * -----------------------------------------------------------------------------
 *                                 DEVICE API
 * -----------------------------------------------------------------------------
 */
int usb_device_mode(int usb_id, const u32 class);
u32 usb_g_ep_read(const usb_dev usb_id, const u32 ep, u8 *ptr, u32 len, u32 block);
u32 usb_g_ep_write(const usb_dev usb_id, u32 ep, const u8 *ptr, u32 len);

u32 hid_tx_data(void *usb_device, const u8 *buffer, u32 len);
int hid_get_ready(int usb_id);
void hid_set_rx_hook(void *priv, void (*rx_hook)(void *priv, u8 *buf, u32 len));

void usb_disable_for_ota();

#endif
