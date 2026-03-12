#ifndef  __UBOOT_H__
#define  __UBOOT_H__


#include "typedef.h"


u32 arch_init();

u8 sfc_mode_boot(void);

u8 *get_isd_cfg_ptr(void);
const void *get_arch_info();
void *get_sys_cfg();

#endif

