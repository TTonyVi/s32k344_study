/* Minimal startup for CM7_0: boot header, vectors, SRAM ECC init, C runtime. */
    .syntax unified
    .thumb

/* Image vector table read by the boot ROM (sBAF). */
    .section .boot_header, "a"
    .word 0x5AA55AA5        /* marker */
    .word 1                 /* boot CM7_0 */
    .word 0
    .word g_vectors         /* CM7_0 vector table */
    .word 0, 0, 0, 0, 0, 0, 0

    .section .vectors, "a"
    .global g_vectors
g_vectors:
    .word __stack_top
    .word Reset_Handler
    .word Fault_Handler     /* NMI */
    .word Fault_Handler     /* HardFault */
    .word Fault_Handler     /* MemManage */
    .word Fault_Handler     /* BusFault */
    .word Fault_Handler     /* UsageFault */
    .word 0, 0, 0, 0
    .word Fault_Handler     /* SVC */
    .word Fault_Handler     /* DebugMon */
    .word 0
    .word Fault_Handler     /* PendSV */
    .word Fault_Handler     /* SysTick */
    /* External IRQ 0..109: not used; a stray interrupt ends in Fault_Handler (red LED). */
    .rept 110
    .word Fault_Handler
    .endr
    /* IRQ 110 = vector 126, offset 0x1F8: FlexCAN0 MB 0..31 (docs/05). */
    .word FlexCAN0_1_IRQHandler

    .text
    .global Reset_Handler
    .thumb_func
Reset_Handler:
    cpsid i

    /* Disable the SWT0 watchdog. */
    ldr r0, =0x40270010
    ldr r1, =0xC520
    str r1, [r0]
    ldr r1, =0xD928
    str r1, [r0]
    ldr r0, =0x40270000
    ldr r1, =0xFF000040
    str r1, [r0]

    /* SRAM must be written once before use (ECC). No stack until done. */
    ldr r0, =__ram_start
    ldr r1, =__ram_end
    movs r2, #0
    movs r3, #0
1:  strd r2, r3, [r0], #8
    cmp r0, r1
    blo 1b

    ldr r0, =g_vectors
    ldr r1, =0xE000ED08     /* VTOR */
    str r0, [r1]
    ldr r0, =__stack_top
    msr msp, r0

    /* Copy .data from flash. */
    ldr r0, =__data_start
    ldr r1, =__data_end
    ldr r2, =__data_load
2:  cmp r0, r1
    bhs 3f
    ldr r3, [r2], #4
    str r3, [r0], #4
    b 2b
3:  /* .bss is already zero from the ECC loop. */
    bl main
4:  b 4b

/* Red LED on, then stop. In the debugger read CFSR E000ED28 and BFAR E000ED38. */
    .thumb_func
Fault_Handler:
    ldr r0, =0x4029131E     /* GPDO29 */
    movs r1, #1
    strb r1, [r0]
5:  b 5b
