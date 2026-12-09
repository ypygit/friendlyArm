#include "i2c_controller.h"
#include "s3c2440friend.h"
#include "interrupt.h"
#include "hwuart.h"

enum {INT_IIC = 27};

static void i2c_controller_config(void);
static void iic_interrupt_routine(int);
static int s3c2440_i2c_translate(i2c_msg_pt, int);
static int s3c2440_i2c_tx(i2c_msg_pt);
static int s3c2440_i2c_rx(i2c_msg_pt);

static i2c_controller_t s3c2440_i2c_controller = {
    .init = i2c_controller_config,
    .translate = s3c2440_i2c_translate,
    .name = "s3c2440_i2c_controller"
 };

i2c_msg_pt p_msg_opert = 0;

static void delay(volatile unsigned int c)
{
    while (c--);
}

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
    //IICCON = (1 << 7) | (0 << 6) | (1 << 5) | (30 << 0);
    IICCON = (1 << 7) | (1 << 6) | (1 << 5) | (0 << 4) | 0;   /* = 0xE0 */

    // [2] register iic interrupt service routine
    register_isr(INT_IIC, iic_interrupt_routine);
}

static int is_last(void)
{
    // 将要开始传输最后一个字节. 1:yes, 0:no
    return p_msg_opert->len_done == (p_msg_opert->len - 1) ? 1 : 0;
}

static void resume_with_ack(void)
{
    unsigned int i2ccon = IICCON;
    
    i2ccon |= (1 << 7);     // enable ack
    i2ccon &= ~(1 << 4);    // Clear pending
    IICCON = i2ccon;
}

static void resume_no_ack(void)
{
    unsigned int i2ccon = IICCON;

    i2ccon &= ~((1 << 7) | (1 << 4));
    IICCON = i2ccon;
}

static void iic_interrupt_routine(int irq)
{
    p_msg_opert->len_done++;
    unsigned int i2c_stat = IICSTAT;
    int idx = 0;

    // TX (ARM Write)
    if (p_msg_opert->flag == 0) {
        if (p_msg_opert->len_done == 0) {
            // write addr done, so check ack
            if (IICSTAT & 1) {    		/* 没有ACK，停止传输 */
                IICSTAT = 0xD0;		    /* 停止信号*/
                IICCON &= ~(1 << 4);    /* 清除中断 */
                p_msg_opert->err = -1;	/* 结束函数中的循环 */
                delay(1000);
                return;
            }
        }

        if (p_msg_opert->len_done < p_msg_opert->len) {
            /* 发送下一个数据 */
            IICDS = p_msg_opert->buff[p_msg_opert->len_done];
            IICCON &= ~(1 << 4);		/* 清除中断，恢复操作 */
        } else {
            /* 数据发送完 */
            IICSTAT = 0xD0;       /* stop */
            IICCON &= ~(1 << 4);  /* 清除中断 */
            delay(1000);
        }
    } else {
        // RX (ARM Read)
        // 写地址产生的中断
        if (p_msg_opert->len_done == 0) {
            if (i2c_stat & 1) {
                IICSTAT = 0x90;
                IICCON &= ~(1 << 4);  /* 清除中断 */
                p_msg_opert->err = -1;
                delay(1000);
            } else {
                // 收到对方 ACK；若只读 1 字节, 紧接着的数据就是最后一个, 需回 NACK
                if (p_msg_opert->len == 1)
                    resume_no_ack();
                else
                    IICCON &= ~(1 << 4);  /* 清除中断 */
                //put_string("slave ack\n");
            }

            return;
        }

        // 收到对方数据: 每个数据中断都先取走 IICDS, 再决定 ACK 还是 STOP
        idx = p_msg_opert->len_done - 1;
        if (idx >= 0 && idx < p_msg_opert->len) {
            p_msg_opert->buff[idx] = IICDS;
        }

        if (p_msg_opert->len_done < p_msg_opert->len) {
            is_last() ? resume_no_ack() : resume_with_ack();
        } else {
            // 最后一个字节已取走, 发 STOP
            IICSTAT = 0x90;
            IICCON &= ~(1 << 4);  /* 清除中断 */
            delay(1000);
        }
    }
}

static int s3c2440_i2c_translate(i2c_msg_pt msg, int cnt)
{
    int i;
    int ret;

    for (i = 0; i < cnt; ++i) {
        if (msg[i].flag == 1) {
            ret = s3c2440_i2c_rx(&msg[i]);
        } else {
            ret = s3c2440_i2c_tx(&msg[i]);
        }

        if (ret < 0) break;
    }

    return ret;
}

// Figure 20-6.
static int s3c2440_i2c_tx(i2c_msg_pt p_msg)
{
    if (!p_msg) {
        return -1;
    }

    p_msg->err = 0;
    p_msg->len_done = -1;
    p_msg_opert = p_msg;

    IICSTAT = (1 << 4);   /* 使能 IIC 串行输出，复位后此位为 0 */

    // addr + write flag
    IICDS = (p_msg->slave_addr << 1) | (0 << 0);

    // M & T Start
    IICSTAT = 0xF0;

    // Wait for all data transfers to complete
    while (!p_msg->err && (p_msg->len_done != p_msg->len));

    return p_msg->err ? -1 : 0;
}

static int s3c2440_i2c_rx(i2c_msg_pt p_msg)
{
    if (!p_msg) {
        return -1;
    }

    p_msg->err = 0;
    p_msg->len_done = -1;
    p_msg_opert = p_msg;

    IICCON |= (1 << 7);   /* 上次读末尾 resume_no_ack() 清掉了 ACK 使能 */
    IICSTAT = (1 << 4);

    // addr + read flag
    IICDS = (p_msg->slave_addr << 1) | (1 << 0);

    // M & R Start
    IICSTAT = 0xB0;

    // Wait for all data transfers to complete
    while (!p_msg->err && p_msg->len_done != p_msg->len);

    return p_msg->err ? -1 : 0;
}
