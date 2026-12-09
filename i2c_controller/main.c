#include "i2c_controller.h"
#include "hwuart.h"

extern int at24cxx_write(unsigned int addr, unsigned char *data, int len);
extern int at24cxx_read(unsigned int addr, unsigned char *buff, int len);

static print_at24cxx_read(void)
{
    unsigned char buff[128] = {'\0'};

    if (!at24cxx_read(0, buff, 64)) {
        put_string(buff);
        put_string("\r\n");
    } else {
        put_string("At24c08 read failed!!!\r\n");
    }
}

static int strlen(const char *s)
{
    int len = 0;
    while (*s != '\0') {
        len++;
        s++;
    }
    return len;
}

void *memset(void *s, int c, int n)
{
    unsigned char *p = (unsigned char *)s;
    unsigned char uc = (unsigned char)c;
    while (n--) {
        *p++ = uc;
    }
    return s;
}

int main(void)
{
    int i;

    init_uart0();
    init_i2c();

    put_string("At24c08 test run\r\n");

    while (1) {
        i = get_c();
        if (i == 'R') {
            print_at24cxx_read();
        } else if (i == 'W') {
            unsigned char *buf = "friendlyArm iic AT244";
            at24cxx_write(0, buf, strlen(buf));
        } else {
            continue;
        }
    }

    return 0;
}
