#include "key_interrupt.h"

int main(void)
{
    led1_init();

    interrupt_init();
    
    keyint_init();

    while(1);

    return 0;
}
