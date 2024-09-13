#include <asm.h>

.section ".entry_function","ax"
ENTRY(_start)

    /* TODO: [p1-task3] setup C runtime environment for the user program */
    la t0, __bss_start     

    la t1, __BSS_END__    // tags are from riscv.lds

loop_clear:
    sd zero, 0(t0)
    addi t0, t0, 8
    bge t1, t0, loop_clear    // initalize bss
  
    # mv t0 , sp          // 保存sp，等后面的赋值

    # addi sp, sp,-32     // 生成栈区

    # sd t0, 0(sp)       // 保存原sp
    # sd ra, 8(sp)      //  保存原ra

    /* TODO: [p1-task3] enter main function */

    addi sp,sp,-8
    sd ra,0(sp)

    call main

    /* TODO: [p1-task3] finish task and return to the kernel, replace this in p3-task2! */
    # ld sp , 0(sp)
    # ld ra , 8(sp)
    ld ra,0(sp)
    addi sp,sp,8
    ret


    /************************************************************/
	/* Do not touch this comment. Reserved for future projects. */
	/************************************************************/
// while(1) loop, unreachable here
loop:
    wfi
    j loop

END(_start)
