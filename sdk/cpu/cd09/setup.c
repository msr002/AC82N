#include "asm/includes.h"
#include "asm/tick_timer.h"
#include "asm/efuse.h"
#include "app_config.h"
#include "asm/clock_define.h"
#include "asm/clock.h"
#include "asm/hadc.h"
#include "boot.h"
#include "timer.h"
#include "event.h"
#include "asm/sys_debug.h"
#include "sdfile.h"
#include "vm.h"
#include "asm/sfc_norflash_api.h"
#include "power/power_api.h"

#define LOG_TAG_CONST       SETUP
#define LOG_TAG             "[SETUP]"
#include "debug.h"

struct maskrom_argv {
    void (*pchar)(char);
    void (*exp_hook)(u32 *);
    void (*local_irq_enable)();
    void (*local_irq_disable)();
    int (*flt)(char **, char *, double, int, int, char, int);
};

extern void app_main(void);
extern void exception_irq_handler(void);
extern void mask_init(const struct maskrom_argv *argv);
extern int flt(char **str, char *end, double num, int size, int precision, char fmt, int flags);
extern void get_wakeup_source(void);
/* extern void get_vir_rtc_status(void); */

u32 stack_magic[4] AT(.stack_magic);
u32 stack_magic0[4] AT(.stack_magic0);
BOOT_INFO boot_info AT(.boot_info);

_WEAK_
void fast_boot_for_app(void)
{
}

int  norflash_set_write_protect(u32 enable, u32 wp_addr)
{
    const struct flash_config_info *flash_p = norflash_get_info();
    if (flash_p == NULL) {
        return -1;
    }
    int r;
    if (enable) {
        r = norflash_write_protect_config(NULL, wp_addr, flash_p);
    } else {
        r = norflash_write_protect_config(NULL, 0, flash_p);
    }
    log_info("norflash write protect area 0 to %d KB!\n", r / 1024);

    return 0;
}

void boot_info_init(void *_info)
{
    BOOT_DEVICE_INFO *info = (BOOT_DEVICE_INFO *)_info;
    memcpy(&(boot_info.sfc), &(info->sfc), sizeof(struct sfc_info));
    boot_info.flash_size = info->fs_info->FlashSize;
    boot_info.vm.align = info->fs_info->align;
    boot_info.chip_id = info->chip_id;
    //必须在时钟初始化前调用,避免时钟初始化时改变DCVDD电压,导致AVBG电压不对
    hadc_avbg_init_for_fast_boot();
    fast_boot_mode_clk();
    fast_boot_for_app();
}

void maskrom_init(void)
{
    struct maskrom_argv argv;
    memset((void *)&argv, 0, sizeof(struct maskrom_argv));
    argv.pchar = putbyte;
    argv.exp_hook = NULL;
#ifndef CONFIG_PRINT_FLOAT_ENABLE
    argv.flt = NULL;
#else
    argv.flt = flt;
#endif
    argv.local_irq_enable = local_irq_enable;
    argv.local_irq_disable = local_irq_disable;
    mask_init(&argv);
}

int main(void)
{
    memset(stack_magic, 0x5a, sizeof(stack_magic));
    memset(stack_magic0, 0x5a, sizeof(stack_magic0));

    maskrom_init();

    wdt_init(WDT_4S);

    //查看PA0长按复位是否使能
    if (efuse_get_pinr_reset_en()) {
        gpio_longpress_pin0_reset_config(IO_PORTA_00, 0, 8, 1, 0);
    }

    //关MCLR
    mclr_reset_sw(0);

    port_init();
    clk_voltage_init(CLOCK_MODE_ADAPTIVE, DVDD_VOL_SEL_123V);
    //clock init
    clk_early_init(CLOCK_PLL_REF_LRC200K, 200000, TCFG_CLOCK_PLL_HZ);
    clk_set("lsb", TCFG_CLOCK_LSB_HZ);
    clk_set("sys", TCFG_CLOCK_SYS_HZ);

#if TCFG_DB_UART_ENABLE
    //uart init
    uart_log_init();
#endif

    sys_timer_init();
    tick_timer_init();
    sys_event_init();

    log_info("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
    log_info("       cd09 setup %s %s", __DATE__, __TIME__);
    log_info("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
    clock_dump();

    power_early_init();
    /* get_vir_rtc_status(); */
    /* reset_source_dump(); */
    /* get_wakeup_source(); */

    /* power_reset_source_dump(); */

    //Register debugger interrupt
    request_irq(IRQ_SDTAP_IDX, 2, exception_irq_handler, 0);
    request_irq(IRQ_EXCEPTION_IDX, 2, exception_irq_handler, 0);

    //debug_init
    debug_init();

    //sdfile init
    sdfile_init();

    //vm_init
    syscfg_vm_init(TCFG_VM_INIT_FAST);

    norflash_set_write_protect(1, boot_info.vm.vm_saddr);

    app_main();
    return 0;
}

void cpu_assert_debug(void)
{
    while (1) {
        asm("nop");
    }
}

