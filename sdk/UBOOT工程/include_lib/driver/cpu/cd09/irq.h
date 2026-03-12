#ifndef  __IRQ_H__
#define  __IRQ_H__

#include "typedef.h"
#include "irq_vec.h"

//---------------------------------------------//
// interrupt install
//---------------------------------------------//

void irq_init(void);
void local_irq_disable();
void local_irq_enable();
void request_irq(u8 index, u8 priority, void (*handler)(void), u8 cpu_id);
void reg_set_ip(unsigned char index, unsigned char priority);
void bit_set_ie(unsigned char index);
void bit_clr_ie(unsigned char index);
void bit_set_swi(unsigned char index);
void bit_clr_swi(unsigned char index);

#define HWI_Install(index, handler, priority) request_irq(index, priority, handler, 0)
#define INTALL_HWI(a,b,c) HWI_Install(a, (unsigned int)b, c)

//---------------------------------------------//
// low power waiting
//---------------------------------------------//

static inline void lp_waiting(int *ptr, int pnd, int cpd, char inum)
{
#if 1
    j32CPU(core_num())->IWKUP_NUM = inum;
    while (!(*ptr & pnd)) {
        asm volatile("idle");
    }
    *ptr |= cpd;
#else
    int con;
    j32CPU(core_num())->IWKUP_NUM = inum;
    asm volatile(
        " goto 2f                      \n\t"
        " 1:                           \n\t"
        " idle                         \n\t"
        " 2:                           \n\t"
        " %0 = [%1]                    \n\t"
        " rep 1 {                      \n\t"  // disable_bpu
        "     if((%0 & %2)==0) goto 1b \n\t"
        " }                            \n\t"
        :"=&r"(con)
        :"r"(ptr), "r"(pnd), "0"(con)
        :
    );
    *ptr = con | cpd;
#endif
}

//---------------------------------------------//
// interrupt enable
//---------------------------------------------//

#define ENABLE_INT enable_int
#define enable_int() asm volatile("sti");

#define DISABLE_INT disable_int
#define disable_int() asm volatile("cli");

//---------------------------------------------//
// interrupt cli/sti
//---------------------------------------------//

static inline int int_cli(void)
{
    int msg;
    asm volatile("cli %0" : "=r"(msg) :);
    return msg;
}

static inline void int_sti(int msg)
{
    asm volatile("sti %0" :: "r"(msg));
}

static inline void j32CPU_testset(u8 volatile *ptr)
{
    asm volatile(
        " 1:            \n\t "
        " testset b[%0] \n\t "
        " ifeq goto 1b  \n\t "
        :
        : "p"(ptr)
        : "memory"
    );
}

static inline void j32CPU_testclr(u8 volatile *ptr)
{
    asm volatile(
        " b[%0] = %1    \n\t "
        :
        : "p"(ptr), "r"(0)
        : "memory"
    );
}



//*********************************************************************************//
//                                                                                 //
//                               end of this module                                //
//                                                                                 //
//*********************************************************************************//

#endif

