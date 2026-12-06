
#ifndef INTERRUPT_ARM920T_H
#define INTERRUPT_ARM920T_H

#if defined(__cplusplus)
extern "C" {
#endif

typedef void(*isr_func_h)(int);

void interrupt_init(void);
void register_interrupt_service_routine(int irq, isr_func_h isr);

#if defined(__cplusplus)
}
#endif

#endif // INTERRUPT_ARM920T_H
