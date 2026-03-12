#ifndef  __CPU_H__
#define  __CPU_H__


typedef unsigned char           u8, bool, BOOL;
typedef char                    s8;
typedef unsigned short          u16;
typedef signed short            s16;
typedef unsigned int            u32;
typedef signed int              s32;
typedef unsigned long long      u64;
typedef u32                     FOURCC;
typedef long long               s64;
typedef unsigned long long      u64;


#define CPU_CORE_NUM     1


#if CPU_CORE_NUM > 1
__attribute__((always_inline))
static int current_cpu_id()
{
    unsigned id;
    asm volatile("%0 = cnum" : "=r"(id) ::);
    return id ;
}

__attribute__((always_inline))
static int core_num(void)
{
    u32 num;
    asm volatile("%0 = cnum" : "=r"(num) :);
    return num;
}

#else
static inline int current_cpu_id()
{
    unsigned id;
    asm volatile("%0 = cnum" : "=r"(id) ::);
    return id ;
}

static inline int core_num(void)
{
    return 0;
}
#endif


#define __asm_csync() \
    do { \
		asm volatile("csync;"); \
    } while (0)


#define CPU_CRITICAL_ENTER()  \
    do { \
        local_irq_disable(); \
    }while(0)


#define CPU_CRITICAL_EXIT() \
    do { \
        local_irq_enable(); \
    }while(0)

#define OS_ENTER_CRITICAL()     CPU_CRITICAL_ENTER()

#define OS_EXIT_CRITICAL()      CPU_CRITICAL_EXIT()

#endif

