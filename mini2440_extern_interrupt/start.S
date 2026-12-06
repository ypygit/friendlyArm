.text
.global _start

_start:
    b _reset        // 0x00000000  Reset  Supervisor
    ldr pc, halt    // 0x00000004  Undefined instruction  Undefined
    ldr pc, halt    // 0x00000008  Software Interrupt  Supervisor
    ldr pc, halt    // 0x0000000C  Abort (prefetch)  Abort
    ldr pc, halt    // 0x00000010  Abort (data)  Abort
    ldr pc, halt    // 0x00000014  Reserved  Reserved
    ldr pc, irq_isr // 0x00000018  IRQ  IRQ
    ldr pc, halt    // 0x0000001C  FIQ

halt:
    .word _halt

irq_isr:
    .word _irq_routine

_reset:
    // [0] disable watchdog
    ldr r0, =0x53000000
    mov r1, #0
    str r1, [r0]

    // [1] init sys clock
    ldr r0, =0x4C000000
    ldr r1, =0xffffffff
    str r1, [r0]

    ldr r0, =0x4C000014
    mov r1, #0x5
    str r1, [r0]

    mrc p15,0,r0,c1,c0,0
    orr r0,r0,#0xc0000000
    mcr p15,0,r0,c1,c0,0

    ldr r0, =0x4C000004
    ldr r1, =(0x5c << 12) | (1 << 4) | 1
    str r1, [r0]

    // [2] set stack for C function call ...
    mov r1, #0
    ldr r0, [r1]  // backup 0 addr to value
    str r1, [r1]  // [w] try write 0 addr
    ldr r2, [r1]  // read 0 addr
    cmp r1, r2
    ldr sp, =0x40000000 + 0x1000 // if nor boot, using Internal SRAM for stack
    moveq sp, #4096
    streq r0, [r1]    

    // [3] init sdram
    bl mini2440_sdram_init

    // [4] relocation (copy operator)
    bl copy_code_to_sdram 
    
    // [5] set bss zero
    bl clear_bss;

    // [6] cpu accept irq
    mrs r0, cpsr
    bic r0, r0, #0x80
    msr cpsr_c, r0

    // [7] run main in sdram
    ldr sp, =0x33e00000
    ldr pc, =main

_halt:
    b _halt

/***************************************************************************************
* Before Run This fllow happened:
* 1. Preserves the address of the next instruction in the appropriate Link Register
* 2. Copies the CPSR into the appropriate SPSR
* 3. Forces the CPSR mode bits to a value which depends on the exception
* 4. Forces the PC to fetch the next instruction from the relevant exception vector
****************************************************************************************/
_irq_routine:
    // [1] set stack for irq mode
    ldr sp, =0x33d00000

    sub lr, lr, #4

    // [2] save context
    stmdb sp!, {r0-r12, lr}

    // [3] handle irq
    bl gen_interrupt_routine

    // [4] restore contex
    ldmia sp!, {r0-r12, pc}^
