#include "asm/norflash.h"
#include "app_config.h"

#if defined(TCFG_NORFLASH_DEV_ENABLE) && TCFG_NORFLASH_DEV_ENABLE

struct spi_platform_data spi2_p_data = {
    .port = {
        TCFG_HW_SPI2_PORT_CLK,
        TCFG_HW_SPI2_PORT_DO,
        TCFG_HW_SPI2_PORT_DI,
        0xff,//d2
        0xff,//d3
        0xff,//cs
    },
    .role = TCFG_HW_SPI2_ROLE,
    .mode = TCFG_HW_SPI2_MODE,
    .clk  = TCFG_HW_SPI2_BAUD,
    .bit_mode = SPI_FIRST_BIT_MSB,
    .cpol = 0,//clk level in idle state:0:low,  1:high
    .cpha = 0,//sampling edge:0:first,  1:second
};

struct norflash_dev_platform_data norflash_dev_data = {
    .spi_hw_num     = HW_SPI2,
    .spi_cs_port    = TCFG_HW_SPI2_PORT_CS,
    .spi_pdata      = &spi2_p_data,
    .start_addr     = 0,
    .size           = 2 * 1024 * 1024,
};

//外置flash读写demo
void ext_norflash_test_demo(void)
{
    static u8 ext_norflash_flag = 0;
    printf("\n***** NORFLASH module test begin *****\n");

    u8 rbuf[64];
    u8 wbuf[64];
    if (ext_norflash_flag == 0) {
        //不能重复初始化
        ext_norflash_init("FLASH", &norflash_dev_data);
        ext_norflash_flag = 1;
    }
    ext_norflash_open("FLASH");

    memset(wbuf, 0x0, 64);
    ext_norflash_write("FLASH", wbuf, 64, 0);

    memset(rbuf, 0x0, 64);
    ext_norflash_read("FLASH", rbuf, 64, 0);
    printf("\nread data:");
    printf_buf(rbuf, 64);

    for (u8 i = 0; i < 64; i++) {
        wbuf[i] = i * 5;
    }
    printf("\nwrite data:");
    printf_buf(wbuf, 64);
    ext_norflash_write("FLASH", wbuf, 64, 0);

    memset(rbuf, 0x0, 64);
    ext_norflash_read("FLASH", rbuf, 64, 0);
    printf("\nread data:");
    printf_buf(rbuf, 64);

    ext_norflash_close("FLASH");

    if (memcmp(rbuf, wbuf, 64) == 0) {
        printf("\n***** NORFLASH test succ *****\n");
    } else {
        printf("\n***** NORFLASH test fail *****\n");
    }

    printf("\n***** NORFLASH module test end *****\n");
}

#endif
