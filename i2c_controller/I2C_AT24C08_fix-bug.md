# AT24C08 读取异常 — 变更说明

日期：2026-12-09
工程：`F:/i2c_controller`（mini2440 / S3C2440 裸机 + AT24C08）

## 1. 问题现象

- 开机后第一次按 `R` 读 EEPROM，串口打印 `At24c08 read failed!!!`；
- 再按一次 `R` 就能正常读出数据，结果为 `friendlyArm iic AT24Cx`（比写入的 `friendlyArm iic AT24Cxx` 少一个 `x`）。

## 2. 根因

**真正的机制是 `IICDS` 的写入被 `IICSTAT` bit4 门控**，不是"START 时输出未使能"。

S3C2440A 官方手册（p.461，IICDS 寄存器）原文：

> IICDS is write-enabled **when serial output enable = 1 in the IICSTAT**. The IICDS value can be read any time, regardless of the current serial output enable bit (IICSTAT) setting.

官方手册（p.460，IICSTAT）原文：

> Bit5 写 1 产生 START：**The data in IICDS will be transferred automatically just after the start signal.** Bit4: 0 = Disable Rx/Tx, 1 = Enable Rx/Tx.

复位后 `IICSTAT` bit4 = 0。原代码顺序是：

```c
IICDS = 0xA0;       // 此刻 bit4=0，写入被门控，未生效；IICDS 仍是复位值/旧值
IICSTAT = 0xF0;     // bit4 置 1（这里的确使能了输出）+ 发 START
                    // START 之后自动发出的是 IICDS 里的旧值，不是 0xA0
```

`0xF0` 本身确实带 bit4=1，所以"输出使能"那一步并没有漏；漏的是**在使能之前写 IICDS**。地址送错，EEPROM 不应答，主控读到 `IICSTAT[0]=1`（NACK）→ `err = -1` → 打印 read failed。这不是误判，是真的没有设备应答。

失败分支写入的 `IICSTAT = 0xD0 / 0x90` 都带 bit4=1，且之后不再清除，所以第二次调用时 `IICDS = 0xA0` 的写入才真正生效，地址正确、收到 ACK → 读取成功。这就是"第一次失败、第二次成功"的原因。

补充：IICDS 复位值是 `0xXX`（未定义），所以若旧值碰巧等于 0xA0，第一次也可能侥幸成功——这也是这类问题表现不稳定的原因。

用户烧录验证确认：按下述修改后首次读不再失败，根因坐实。

## 3. 变更清单

本次共修改 2 个源文件，未改 `main.c`、`Makefile` 及任何头文件。

| 文件 | 位置 | 变更内容 | 作用 |
|---|---|---|---|
| `s3c2440_i2c_controller.c` | `s3c2440_i2c_tx()` | 写 IICDS 前加 `IICSTAT = (1 << 4);` | 根因修复：先解除 IICDS 写门控，再写从机地址 |
| `s3c2440_i2c_controller.c` | `s3c2440_i2c_rx()` | 加 `p_msg->err = 0;` | 与 TX 保持一致，避免沿用旧错误状态 |
| `s3c2440_i2c_controller.c` | `s3c2440_i2c_rx()` | 加 `IICCON |= (1 << 7);` | 恢复 ACK 使能（上次读末尾 `resume_no_ack()` 会清掉） |
| `s3c2440_i2c_controller.c` | `s3c2440_i2c_rx()` | 写 IICDS 前加 `IICSTAT = (1 << 4);` | 根因修复：读方向同样需先解除写门控 |
| `s3c2440_i2c_controller.c` | `iic_interrupt_routine()` RX 分支 | 把取 `IICDS` 提到条件判断之前，最后一字节也存进 buff | 修复少一个 `x` 的 off-by-one |
| `s3c2440_i2c_controller.c` | `iic_interrupt_routine()` RX 地址中断 | `len == 1` 时调 `resume_no_ack()` | 修复只读 1 字节时末字节回 ACK 而非 NACK 的协议瑕疵 |
| `i2c_at24cxx.c` | 文件头 | 新增 `delay_ms()` | 字节写后等待 EEPROM 内部写周期 |
| `i2c_at24cxx.c` | 文件头 | 新增 `at24c08_slave_addr()` | 把 24C08 高 2 位字地址并入器件地址 |
| `i2c_at24cxx.c` | `at24cxx_write()` | `ret` 初始化为 0；写成功后 `delay_ms(10)`；从机地址改用新函数；`addr++` 移到循环末尾 | 消除写周期竞争、支持全片寻址 |
| `i2c_at24cxx.c` | `at24cxx_read()` | 用局部 `unsigned char word_addr` 取代 `(unsigned char*)&addr`；读写两个 msg 的从机地址改用新函数 | 消除大小端依赖、支持全片寻址 |

> 说明：`i2c_at24cxx.c` 的改动源于早期"EEPROM 写周期未等待"的假设，实验证明它**不是**首次读失败的根因，但改动本身正确，予以保留。

## 4. 关键代码

### 4.1 `s3c2440_i2c_tx()`（根因修复）

```c
    p_msg->err = 0;
    p_msg->len_done = -1;
    p_msg_opert = p_msg;

    // IICDS 只有在 IICSTAT bit4=1 时才可写入: 先解除写门控, 再写从机地址
    IICSTAT = (1 << 4);

    IICDS = (p_msg->slave_addr << 1) | (0 << 0);
    IICSTAT = 0xF0;                 /* M/T + START */
```

### 4.2 `s3c2440_i2c_rx()`（根因修复）

```c
    p_msg->err = 0;
    p_msg->len_done = -1;
    p_msg_opert = p_msg;

    // 同上: 先解除 IICDS 写门控, 再写从机地址
    IICCON |= (1 << 7);             /* 读模式下 ACK 周期要回应 ACK */
    IICSTAT = (1 << 4);

    IICDS = (p_msg->slave_addr << 1) | (1 << 0);
    IICSTAT = 0xB0;                 /* M/R + START */
```

顺序要求：**先 `IICSTAT = 0x10`（解除 IICDS 写门控），再写 `IICDS`（从机地址真正锁存），最后 `IICSTAT = 0xF0 / 0xB0`（START 后自动送出 IICDS 里的地址）**。不能合并成一步。

### 4.4 `iic_interrupt_routine()` RX 分支（读不全修复）

```c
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
```

关键点：`idx < len` 的边界检查保证只有数据字节才写入（地址相位中断 `len_done==0` 时 `idx=-1` 被挡掉）；最后一个字节在发 STOP **之前**已从 `IICDS` 取走，不再丢失。

### 4.5 `iic_interrupt_routine()` RX 地址中断（单字节读修复）

`s3c2440_i2c_rx()` 开头执行了 `IICCON |= (1 << 7)` 打开 ACK 使能。读 23 字节时，倒数第二个数据中断会调 `resume_no_ack()`，最后一个字节正确回 NACK；但**只读 1 字节**时没有"倒数第二个数据中断"，地址中断的 ACK 正常分支原本只清 pending 就返回，ACK 使能一直保持 1，唯一的字节回的是 ACK 而非协议要求的 NACK。

```c
            } else {
                // 收到对方 ACK；若只读 1 字节, 紧接着的数据就是最后一个, 需回 NACK
                if (p_msg_opert->len == 1)
                    resume_no_ack();
                else
                    IICCON &= ~(1 << 4);  /* 清除中断 */
            }
```

`resume_no_ack()` 同时清 ACK 使能位和 pending，等价于在读到唯一字节前关闭 ACK。`len > 1` 时行为完全不变。依据：同款 2440 I2C 教程的中断服务程序在地址中断里用 `isLastData()` 判断并调用 `resume_iic_without_ack()`。

### 4.3 `i2c_at24cxx.c`（辅助修改）

```c
/* FCLK = 400MHz, -O0 下约 1ms */
static void delay_ms(unsigned int ms)
{
    volatile unsigned int i;

    while (ms--) {
        for (i = 0; i < 100000; ++i)
            ;
    }
}

/* 24C08 共 1KB, 字地址的高 2 位(P1/P0)要并进器件地址的 A1/A0 位 */
static unsigned char at24c08_slave_addr(unsigned int addr)
{
    return AT24C08_ADDR | (((addr >> 8) & 0x3) << 1);
}
```

写流程：`buff[0] = (unsigned char)addr;` → 用 `at24c08_slave_addr(addr)` → 传输 → `delay_ms(10);` → `addr++;`。
读流程：`word_addr = (unsigned char)addr; slave_addr = at24c08_slave_addr(addr);`，两个 msg 共用 `slave_addr`，字地址 msg 用 `&word_addr`。

## 5. 验证结果

- 静态检查：两个改动文件均通过 `gcc -fsyntax-only -Wall`（本机 gcc，未做交叉编译）。
- 硬件验证：用户重新编译烧录后反馈，`s3c2440_i2c_tx/rx` 的修改**有效**，首次读不再报 `At24c08 read failed!!!`。
- 第二处修复（RX off-by-one）：源码已修改并通过语法检查，**待用户烧录验证**读出的 23 个字符是否完整（末尾 `x` 是否回来）。
- 第三处修复（单字节读 NACK）：源码已修改并通过语法检查，**待用户烧录验证**只读 1 字节场景；此前代码数据本身能读到，只是末字节回 ACK 不规范。

## 6. 第二处修复：RX 最后一字节丢失（off-by-one）

`s3c2440_i2c_controller.c` 的 `iic_interrupt_routine()` RX 分支原写法：

```c
if (p_msg_opert->len_done < p_msg_opert->len) {
    idx = p_msg_opert->len_done - 1;
    p_msg_opert->buff[idx] = IICDS;
    ...
} else {
    IICSTAT = 0x90;                 /* len_done == len 时直接 STOP */
    ...
}
```

当 `len_done == len`（最后一字节中断）时走 `else`，没有把 `IICDS` 存进 `buff[len-1]`，所以读 23 字节只落 22 字节，`buff[22]` 保持初始化值 0，串口上不显示，表现为少一个 `x`。**现已应用第 4.4 节的修法：先取数据、再判断 ACK/STOP。** 注意 `is_last()` 的 NACK 时机保持不变——倒数第二次中断（`len_done==len-1`）就发 NACK，最后一次中断只取数据并发 STOP，符合 I2C 主机读最后一字节应回 NACK 的规范。

其他已知隐患（未改）：TX 只在 `len_done == 0` 检查 ACK；`i2c_controller_translate()` 的 `ret` 在 `cnt == 0` 时未初始化；`main.c` 忽略 `at24cxx_write()` 返回值；24C08 页写边界未处理。

## 7. 回滚

如需回到修改前状态，删除第 4.1、4.2 节中新增的三行（`IICSTAT = (1 << 4);` 两行、`IICCON |= (1 << 7);` 一行）、`s3c2440_i2c_rx()` 的 `p_msg->err = 0;`、第 4.4 节的 RX 分支改动（恢复为"先判断 `len_done < len` 再取数据"）、第 4.5 节地址中断的 `len == 1` 判断，以及 `i2c_at24cxx.c` 中新增的两个辅助函数和相应调用即可。
