#ifndef  __TYPEDEF_H__
#define  __TYPEDEF_H__

#include "string.h"
#include "stdarg.h"
#include "sfr.h"
#include "csfr.h"
#include "cpu.h"


#define ALIGNE(x) 		            __attribute__((aligned(x)))
#define sec(x) 			            __attribute__((section(#x)))
#define SEC(x) 			            __attribute__((section(#x)))
#define sec_used(x) 	            __attribute__((section(#x),used))
#define SET(x)                      __attribute__((x))
#define _GNU_PACKED_	            __attribute__((packed))
#define _INLINE_                    __attribute__((always_inline))
#define SET_INTERRUPT               __attribute__((interrupt("")))
#define AT(x)                       __attribute__((section(#x)))
#define _WEAK_	                    __attribute__((weak))

typedef unsigned char               u8, bool;
typedef char                        s8;
typedef unsigned short              u16;
typedef signed short                s16;
typedef unsigned int                u32;
typedef signed int                  s32;
typedef unsigned long long          u64;
typedef signed long long            s64;

typedef unsigned char		uint8_t;
typedef unsigned short int	uint16_t;
typedef unsigned int		uint32_t;


#if defined(SFC_MODE_EN)
#define AT_SPI_CODE         AT(.vm_sfc.text.cache)
#else
#define AT_SPI_CODE
#endif

#define BIT(n)                      (1 << n)

#define ARRAY_SIZE(array) (sizeof(array)/sizeof(array[0]))

#define FALSE    0
#define TRUE    1
#define false    0
#define true    1
#ifndef NULL
#define NULL    0
#endif // NULL



#define     PRINTF_FLOAT    0

#define SFR(sfr, start, len, dat)   (sfr = (sfr & ~((~(0xffffffff << (len))) << (start))) | (((dat) & (~(0xffffffff << (len)))) << (start)))

extern volatile unsigned long jiffies ;
#define time_after(a,b)					((long)(b) - (long)(a) < 0)
#define time_before(a,b)				time_after(b,a)

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif



#define ASSERT(a,...)   \
		do { \
			if(!(a)){ \
				printf("file:%s, line:%d ", __FILE__, __LINE__); \
				printf("ASSERT-FAILD: "#a" "__VA_ARGS__); \
                while(1);\
			} \
		}while(0);


#endif  /*TYPEDEF_H*/
