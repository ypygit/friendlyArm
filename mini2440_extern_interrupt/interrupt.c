#include "s3c2440friend.h"
#include "interrupt.h"

isr_func_h isr_vec[32];

void register_interrupt_service_routine(int irq, isr_func_h isr)
{
    isr_vec[irq] = isr;
}

void gen_interrupt_routine(void)
{

}
