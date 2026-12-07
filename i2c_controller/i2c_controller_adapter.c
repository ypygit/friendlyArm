#include "i2c_controller.h"

#define I2C_CONTROLLER_CNT 2

static i2c_controller_pt i2c_controllers[I2C_CONTROLLER_CNT];

static i2c_controller_pt active = 0;

static int strcmp_(const char *s1, const char *s2);

void register_i2c_controller(i2c_controller_pt i2c_ctrler)
{
    int i;

    for (i = 0; i < I2C_CONTROLLER_CNT; ++i) {
        if (!i2c_controllers[i]) {
            i2c_controllers[i] = i2c_ctrler;
        }
    } 
}

void select_i2c_controller(const char *name)
{
    int i;

    for (i = 0; i < I2C_CONTROLLER_CNT; ++i) {
        if (i2c_controllers[i] && !strcmp_(i2c_controllers[i]->name, name)) {
            active = i2c_controllers[i];
            break;
        }
    }
}

int i2c_controller_translate(i2c_msg_pt msg, int cnt)
{
    int err = -1;

    if (active) {
        active->translate(msg, cnt);
        err = 0;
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