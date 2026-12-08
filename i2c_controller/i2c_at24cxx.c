#include "i2c_controller.h"

#define AT24C08_ADDR 0x50

void at24cxx_write(unsigned int addr, unsigned char *data, int len)
{
    int i;
    unsigned char buff[2];
    i2c_msg_t i2c_msg;

    for (i = 0; i < len; ++i) {
        buff[0] = addr++;
        buff[1] = data[i];

        i2c_msg.slave_addr = AT24C08_ADDR;
        i2c_msg.flag = 0; /** write */
        i2c_msg.err = 0;
        i2c_msg.len_done = -1;
        i2c_msg.buff = buff;
        i2c_msg.len = 2;

        i2c_controller_translate(&i2c_msg, 1);
    }
}

void at24cxx_read(unsigned int addr, unsigned char *buff, int len)
{
    i2c_msg_t i2c_msgs[2] = {
        [0] = {
            .slave_addr = AT24C08_ADDR,
            .flag = 0, /** write */
            .err = 0,
            .len_done = -1,
            .buff = &addr,
            .len = 1
        },
        [1] = {
            .slave_addr = AT24C08_ADDR,
            .flag = 1, /** read */
            .err = 0,
            .len_done = -1,
            .buff = buff,
            .len = len
        }
    };

    i2c_controller_translate(i2c_msgs, 2);
}