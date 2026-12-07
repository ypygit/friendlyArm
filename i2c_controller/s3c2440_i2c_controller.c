#include "i2c_controller.h"

static void s3c2440_i2c_ctrler_init(void);
static void s3c2440_i2c_translate(i2c_msg_pt msg, int cnt);
static void s3c2440_i2c_tx(i2c_msg_pt msg, int cnt);
static void s3c2440_i2c_rx(i2c_msg_pt msg, int cnt);

static i2c_controller_t s3c2440_i2c_controller = {
    .init = s3c2440_i2c_ctrler_init,
    .translate = s3c2440_i2c_translate,
    .name = "s3c2440_i2c_controller"
 };

void s3c2440_i2c_ctrler_init(void)
{
    register_i2c_controller(&s3c2440_i2c_controller);
}

void s3c2440_i2c_translate(i2c_msg_pt msg, int cnt)
{
    if (msg->flag) {
        s3c2440_i2c_rx(msg, cnt);
    } else {
        s3c2440_i2c_tx(msg, cnt);
    }
}

void s3c2440_i2c_tx(i2c_msg_pt msg, int cnt)
{

}

void s3c2440_i2c_rx(i2c_msg_pt msg, int cnt)
{

}