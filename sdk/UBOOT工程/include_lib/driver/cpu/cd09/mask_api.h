#ifndef  __MASK_API_H__
#define  __MASK_API_H__

#include "typedef.h"

void exception_analyze(u32 *sp);

struct maskrom_argv {
    void (*pchar)(char);
    void (*exp_hook)(u32 *);
    void (*local_irq_enable)();
    void (*local_irq_disable)();
    int (*flt)(char **, char *, double, int, int, char, int);
};

extern void mask_init(const struct maskrom_argv *argv);


static void mask_api_init(void *pchar, void *exp_hook)
{
    struct maskrom_argv table;
    memset((void *)&table, 0, sizeof(struct maskrom_argv));
    table.exp_hook = exp_hook;
    table.pchar = pchar;
    mask_init(&table);
}

#endif  /*MASK_API_H*/

