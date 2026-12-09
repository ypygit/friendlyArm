TARGET   = i2c_at24cxx
I2C_ELF = $(TARGET)_elf
I2C_BIN = $(TARGET).bin

CFLAGS += -DS2C2440_IIC_CONTROLLER

CROSS_COMPILE ?= arm-linux-
CC 			  := $(CROSS_COMPILE)gcc
LD 			  := $(CROSS_COMPILE)ld
OBJCOPY 	  := $(CROSS_COMPILE)objcopy
OBJDUMP 	  := $(CROSS_COMPILE)objdump

CSRCS     := $(wildcard *.c)
ASMS      := $(wildcard *.S)
ALL_OBJS  := $(CSRCS:.c=.o) $(ASMS:.S=.o)
BOOT_OBJS := start.o boot.o nand.o sdram_64M_32BW.o
OBJS      := $(BOOT_OBJS) $(filter-out $(BOOT_OBJS), $(ALL_OBJS))

all: $(I2C_ELF)
	$(OBJCOPY) -O binary -S $< $(I2C_BIN)
	$(OBJDUMP) -D $< > $(<:_elf=.dis)

$(I2C_ELF): $(OBJS)
	$(LD) -Ti2c_ctrler.lds $^ -o $@

clean:
	rm -f *.o *.dis *.bin $(I2C_ELF)

.PHONY: all clean
