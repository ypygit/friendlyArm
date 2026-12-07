#include "i2c_controller.h"

void at24cxx_write_data(unsigned int addr, unsigned char *buff, int len)
{
    i2c_msg_t i2c_msg = {};

    i2c_controller_translate(&i2c_msg, 1);
}