#include "interrupt.h"
#include "led.h"
#include "s3c2440friend.h"

enum {EINT8_23 = 5};
enum {EINT8 = 8};

// GPIO-G_0 interrupt service routine
static void gpiog0_int_routine(int irq)
{
    unsigned int eint = EINTPEND;
    
    if (irq == EINT8_23) {
        if (eint & (1 << EINT8)) { 
            static int on = 0;
            on = !on;
            led1_switch(on ? LED_ON : LED_OFF);
        }
    }

    // cleard
    EINTPEND = eint;
}

void keyint_init(void)
{
    // GPG0 = EINT[8]
    GPGCON &= ~(3u << 0);
    GPGCON |=  (2u << 0);

    // Falling edge triggered
    EXTINT1SIGMOD &= ~(0xf << 0);
    EXTINT1SIGMOD |=  (0x2 << 0);

    register_interrupt_service_routine(EINT8_23, gpiog0_int_routine);
}
