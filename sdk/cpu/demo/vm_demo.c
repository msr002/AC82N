#include "system/includes.h"
#include "vm.h"

void vm_demo_test(void)
{
    vm_hdl hdl = 20;
    u8 rbuf[32];
    u8 wbuf[32];
    vm_eraser();

    for (u8 i = 0; i < 10; i++) {
        memset(wbuf, i, 32);
        memset(rbuf, 0, 32);
        vm_write(hdl, wbuf, 32);
        vm_read(hdl, rbuf, 32);
        if (memcmp(wbuf, rbuf, 32)) {
            printf("vm_test:%d, err\n", i);
        } else {
            printf("vm_test:%d, succ\n", i);
        }
    }
    printf("\nvm test_over\n");
}





