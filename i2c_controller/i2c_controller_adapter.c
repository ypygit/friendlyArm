#include "i2c_controller.h"

#if defined(S2C2440_IIC_CONTROLLER)
#include "s3c2440_i2c_controller.h"
#endif

#define I2C_CONTROLLER_CNT 2

static i2c_controller_pt i2c_controllers[I2C_CONTROLLER_CNT];

static i2c_controller_pt active = 0;

static int strcmp_(const char *s1, const char *s2);

void init_i2c(void)
{
#if defined(S2C2440_IIC_CONTROLLER)
    s3c2440_i2c_controller_register();
#endif

    select_i2c_controller("s3c2440_i2c_controller");

    if (active) {
        active->init();
    }
}

void register_i2c_controller(i2c_controller_pt i2c_ctrler)
{
    int i;

    for (i = 0; i < I2C_CONTROLLER_CNT; ++i) {
        if (!i2c_controllers[i]) {
            i2c_controllers[i] = i2c_ctrler;
            break;
        }
    } 
}

void select_i2c_controller(const char *name)
{
    int i;

    for (i = 0; i < I2C_CONTROLLER_CNT; ++i) {
        if (i2c_controllers[i] &&
            (0 == strcmp_(i2c_controllers[i]->name, name))) {
            active = i2c_controllers[i];
            break;
        }
    }
}

int i2c_controller_translate(i2c_msg_pt msg, int cnt)
{
    int err = -1;

    if (active) {
        err = active->translate(msg, cnt);
    }

    return err;
}

int strcmp_(const char *s1, const char *s2)
{
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }

    return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}
