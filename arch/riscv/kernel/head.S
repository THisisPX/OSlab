/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2012 Regents of the University of California
 */

#include <asm.h>
#include <csr.h>

#define KERNEL_STACK		0x59000000 //
// #define MAIN_IN_C       0x5020116a  // tag add  // ????

.section ".entry_function","ax"
.equ MAIN_IN_C, 0x5020116a
ENTRY(_start)
  /* Mask all interrupts */
  csrw CSR_SIE, zero
  csrw CSR_SIP, zero

  /* TODO: [p1-task2] clear BSS for flat non-ELF images */
  

  la t0, __bss_start

  la t1, __BSS_END__    // tags are from riscv.lds

loop_clear:
    sd zero, 0(t0)
    addi t0, t0, 8
    bge t1, t0, loop_clear    // initalize bss
  
    la sp, KERNEL_STACK  //set stack space 
    j main        // there is must "j" because maybe some odds code will below it

  /* TODO: [p1-task2] setup C environment */

 

  



loop:
  wfi
  j loop

END(_start)
