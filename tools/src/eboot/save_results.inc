; All other answer-only dialogs tail-call their unchanged native callback.
; Recipe 25 uses a private 128x16 T4 image and the original resident CLUT.
.autoregion
    .align 4
    .func draw_save_results_prompt
        li t0,0x0895B940
        lbu t0,0x5E(t0)
        li t1,25
        beq t0,t1,@@question
         nop
        j 0x08887FB8
         nop
      @@question:
        addiu sp,sp,-0x50
        sw ra,0x4C(sp)
        sw s0,0x48(sp)
        jal 0x08887FB8
         move s0,a0
        li t0,0x0893A920
        lw a0,0x40(t0)
        addiu a0,a0,12
        addiu a1,sp,0x20
        li t1,8
      @@copy:
        lw t0,0(a0)
        sw t0,0(a1)
        addiu a0,a0,4
        addiu a1,a1,4
        addiu t1,t1,-1
        bnez t1,@@copy
         nop
        la t0,save_results_pixels
        sw t0,0x20(sp)
        li t0,0x00100080
        sw t0,0x24(sp)
        sw t0,0x30(sp)
        addiu a0,sp,0x20
        move a1,zero
        jal 0x0882FB00
         move a2,zero
        sw zero,0(sp)
        sw s0,4(sp)
        li t0,0x007200B0
        sw t0,8(sp)
        li t0,0x00100080
        sw t0,0x10(sp)
        sw t0,0x14(sp)
        move a0,sp
        addiu a1,sp,0x10
        move a2,zero
        jal 0x0882FF98
         move a3,zero
        lw s0,0x48(sp)
        lw ra,0x4C(sp)
        jr ra
         addiu sp,sp,0x50
    .endfunction
.endautoregion
