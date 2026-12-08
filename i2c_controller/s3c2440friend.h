#ifndef _S3C2440_FRIENDLY_H
#define _S3C2440_FRIENDLY_H

#define _MMIO8_ADDR(addr) (*(volatile unsigned char *)(addr))
#define _MMIO32_ADDR(addr) (*(volatile unsigned int *)(addr))

// GPIO @{
/** B */
#define GPBCON _MMIO32_ADDR(0x56000010)
#define GPBDAT _MMIO32_ADDR(0x56000014)
#define GPBUP  _MMIO32_ADDR(0x56000018)

/** H */
#define GPHCON _MMIO32_ADDR(0x56000070)
#define GPHDAT _MMIO32_ADDR(0x56000074)
#define GPHUP  _MMIO32_ADDR(0x56000078)

/** G */
#define GPGCON        _MMIO32_ADDR(0x56000060) // EINT8(GPGCON[0]= 0b10 --> EINT[8])
//@}

// External INTERRUPT @{
#define EXTINT1SIGMOD _MMIO32_ADDR(0x5600008c) // Setting the signaling method(/ \ ……)
#define EINTMASK      _MMIO32_ADDR(0x560000a4) // EINT8-> EINTMASK[8], 0 = enable interrupt
#define EINTPEND  _MMIO32_ADDR(0x560000a8)     // EINT8-> EINTPEND[8] It is cleard by writing 1. 1 = Occur interrupt
//}

#define SRCPND    _MMIO32_ADDR(0X4A000000) // Indicate the interrupt request status, EINT8_23 [5] 0 = Not requested, 1 = Requested 
#define INTMOD    _MMIO32_ADDR(0X4A000004) // EINT8_23 [5] 0 = IRQ, 1 = FIQ 
#define INTMSK    _MMIO32_ADDR(0X4A000008) // 0 = Interrupt service is available. EINT8_23 [5]
#define INTPND    _MMIO32_ADDR(0X4A000010) // 1 = The interrupt source has asserted the interrupt request.
#define INTOFFSET _MMIO32_ADDR(0X4A000014) // Indicate the IRQ interrupt request source 

// UART @{
/** 0 */
#define ULCON0      _MMIO32_ADDR(0x50000000)
#define UCON_0      _MMIO32_ADDR(0x50000004)
#define UBRDIV0     _MMIO32_ADDR(0x50000028)
#define UTRSTAT0    _MMIO32_ADDR(0x50000010)
#define UTXH0       _MMIO8_ADDR(0x50000020)
#define URXH0       _MMIO8_ADDR(0x50000024)
// @}

// memory controller @{
/** sdram */
#define BWSCON      _MMIO32_ADDR(0x48000000)
#define BANKCON6    _MMIO32_ADDR(0x4800001C)
#define BANKCON7    _MMIO32_ADDR(0x48000020)
#define SDRAMREFR   _MMIO32_ADDR(0x48000024)
#define BANKSIZE    _MMIO32_ADDR(0x48000028)
#define BKMODSET_6  _MMIO32_ADDR(0x4800002C)
#define BKMODSET_7  _MMIO32_ADDR(0x48000030)
//@}

// NAND FLASH CONTROLLER @{
#define NFCONF _MMIO32_ADDR(0x4E000000)
#define NFCONT _MMIO32_ADDR(0x4E000004)
#define NFCMMD _MMIO8_ADDR(0x4E000008)
#define NFADDR _MMIO8_ADDR(0x4E00000C)
#define NFDATA _MMIO8_ADDR(0x4E000010)
#define NFSTAT _MMIO8_ADDR(0x4E000020)
// @}

// IIC-BUS @{
/** GPIO-E */
#define GPECON  _MMIO32_ADDR(0x56000040) // GPECON[14] for IICSCL, GPECON[15] for IICSDA

/** IIC-Bus Block */
#define IICCON  _MMIO32_ADDR(0x54000000)
#define IICSTAT  _MMIO32_ADDR(0x54000004) // [7:6] 10: Master RX mode, 11: Master TX mode
#define IICADD  _MMIO32_ADDR(0x54000008)
#define IICDS  _MMIO32_ADDR(0x5400000C)   // IIC-Bus tx/rx data shift register
//}

#endif
