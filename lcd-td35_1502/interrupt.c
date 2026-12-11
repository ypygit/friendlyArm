#include "s3c2440friend.h"
#include "interrupt.h"

isr_func_h isr_vec[32];

void register_interrupt_service_routine(int irq, isr_func_h isr)
{
    isr_vec[irq] = isr;

    INTMSK &= ~(1 << irq);
    INTMOD &= ~(1 << irq);
}

void gen_interrupt_routine(void)
{
    int irq = 0;

    irq = INTOFFSET;
    
    if (irq < 32 && isr_vec[irq] != 0) {
        isr_vec[irq](irq);
    }

    SRCPND = (1 << irq);       //  = ok, |= bad
    INTPND = (1 << irq);
}

void interrupt_init(void)
{
    EINTMASK &= ~(1 << 8);
}
