#ifndef  __IRQ_VEC_H__
#define  __IRQ_VEC_H__


#define IRQ_EMUEXCPT_IDX        0
#define IRQ_EXCEPTION_IDX       1
#define IRQ_SYSCALL_IDX         2
#define IRQ_TICK_TMR_IDX        3
#define IRQ_TIME0_IDX           4
#define IRQ_TIME1_IDX           5
#define IRQ_TIME2_IDX           6
#define IRQ_UART0_IDX           7
#define IRQ_UART1_IDX           8
#define IRQ_UART2_IDX           9
#define IRQ_SPI0_IDX            10
#define IRQ_SPI1_IDX            11
#define IRQ_IIC0_IDX            12
#define IRQ_IIC1_IDX            13
#define IRQ_PORT_IDX            14
#define IRQ_GPADC_IDX           15
#define IRQ_GPCNT_IDX           16
#define IRQ_USB_SOF_IDX         17
#define IRQ_USB_CTRL_IDX        18
#define IRQ_TIME3_IDX           19
#define IRQ_MCPWM_TMR_IDX       20
#define IRQ_PMU_SOFT_IDX        21
#define IRQ_PMU_TMR0_IDX        22
#define IRQ_PMU_TMR1_IDX        23

#define IRQ_SOFT0_IDX           60
#define IRQ_SOFT1_IDX           61
#define IRQ_SOFT2_IDX           62
#define IRQ_SOFT3_IDX           63



#define MAX_IRQ_ENTRY_NUM       64

extern u32 _IRQ_MEM_ADDR[];
#define IRQ_MEM_ADDR    (_IRQ_MEM_ADDR)


#endif

