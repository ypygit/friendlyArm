#ifndef MINI2440_I2C_CONTROLLER_H
#define MINI2440_I2C_CONTROLLER_H

#if defined(__cplusplus)
extern "C" {
#endif

typedef struct i2c_msg 
{
    unsigned short slave_addr;
    int flag;
    unsigned char *buff;
    unsigned short len;
} i2c_msg_t, *i2c_msg_pt;

typedef struct i2c_controller
{
    void (*init)(void);
    void (*translate)(i2c_msg_pt msg, int cnt);
    char *name;
} i2c_controller_t, *i2c_controller_pt;

void register_i2c_controller(i2c_controller_pt i2c_ctrler);
void select_i2c_controller(const char *name);
int i2c_controller_translate(i2c_msg_pt msg, int cnt);

#if defined(__cplusplus)
}
#endif

#endif // MINI2440_I2C_CONTROLLER_H
