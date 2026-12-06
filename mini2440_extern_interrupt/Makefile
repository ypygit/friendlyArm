EXTINT_ELF = keyextint_elf
EXTINT_BIN = keyextint.bin

CROSS_COMPILE ?= arm-linux-
CC 			  := $(CROSS_COMPILE)gcc
LD 			  := $(CROSS_COMPILE)ld
OBJCOPY 	  := $(CROSS_COMPILE)objcopy
OBJDUMP 	  := $(CROSS_COMPILE)objdump

CSRCS 		  := $(wildcard *.c)
ASMS 		  := $(wildcard *.S)
OBJS 		  := $(CSRCS:.c=.o) $(ASMS:.S=.o)

all: $(EXTINT_ELF)
	$(OBJCOPY) -O binary -S $< $(EXTINT_BIN)
	$(OBJDUMP) -D $< > $(<:_elf=.dis)

$(EXTINT_ELF): $(OBJS)
	$(LD) -Textint.lds $^ -o $@

clean:
	rm -f *.o *.dis *.bin $(EXTINT_ELF)

.PHONY: all clean
