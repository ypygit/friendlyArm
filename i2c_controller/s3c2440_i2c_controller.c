#include "i2c_controller.h"
#include "s3c2440friend.h"
#include "interrupt.h"

enum {INT_IIC = 27};

static void i2c_controller_config(void);
static void iic_interrupt_routine(int);
static void s3c2440_i2c_translate(i2c_msg_pt, int);
static void s3c2440_i2c_tx(i2c_msg_pt);
static void s3c2440_i2c_rx(i2c_msg_pt);

static i2c_controller_t s3c2440_i2c_controller = {
    .init = i2c_controller_config,
    .translate = s3c2440_i2c_translate,
    .name = "s3c2440_i2c_controller"
 };

void s3c2440_i2c_controller_register(void)
{
    register_i2c_controller(&s3c2440_i2c_controller);
}

static void i2c_controller_config(void)
{
    // [0] GPIO multiplexing for iic
    GPECON &= ~((3 << 28) | (3 << 30));
	GPECON |= ((2 << 28) | (2 << 30));

    // [1] iic controller config
    IICCON = (1 << 7) | (0 << 6) | (0 << 5) | (30 < 0);

    // [2] register iic interrupt service routine
    register_isr(INT_IIC, iic_interrupt_routine);
}

static void iic_interrupt_routine(int irq)
{
    
}

static void s3c2440_i2c_translate(i2c_msg_pt msg, int cnt)
{
    int i;

    for (i = 0; i < cnt; ++i) {
        if (msg[i].flag == 1) {
            s3c2440_i2c_rx(&msg[i]);
        } else {
            s3c2440_i2c_tx(&msg[i]);
        }
    }
}

static void s3c2440_i2c_tx(i2c_msg_pt msg)
{

}

static void s3c2440_i2c_rx(i2c_msg_pt msg)
{

}
