; The native checkpoint star is 128x64 scaled about the supplied node origin.
; Center the readable callout on that actual projected star and connect it.
.autoregion
    .align 4
    .func layout_checkpoint_anchor
        li t2,0x42800000
        mtc1 t2,f13
        mul.s f13,f12,f13
        trunc.w.s f13,f13
        mfc1 t2,f13
        addiu a2,t2,-64
        jr ra
         addiu a3,t2,4
    .endfunction

    .align 4
    .func draw_checkpoint_anchor
        addiu sp,sp,-0x50
        sw ra,0x4C(sp)
        swc1 f12,0x48(sp)
        sw a0,0x30(sp)
        sw a1,0x34(sp)
        sw a2,0x38(sp)
        sw a3,0x3C(sp)
        sw t0,0x40(sp)
        li t1,0x00D20180 ; Reserved pointer U384,V210.
        sw t1,0(sp)
        sw t0,4(sp)
        addiu t1,a2,56
        sh t1,8(sp)
        addiu t1,a3,-12
        sh t1,10(sp)
        sh zero,12(sp)
        sh zero,14(sp)
        li t1,16
        sh t1,0x10(sp)
        sh t1,0x12(sp)
        sh t1,0x14(sp)
        sh t1,0x16(sp)
        move a0,sp
        addiu a1,sp,0x10
        move a2,zero
        jal 0x0882FF98
         move a3,zero
        lw a0,0x30(sp)
        lw a1,0x34(sp)
        lw a2,0x38(sp)
        lw a3,0x3C(sp)
        lw t0,0x40(sp)
        li t1,0x3F800000
        mtc1 t1,f12
        jal 0x088245F0
         nop
        lwc1 f12,0x48(sp)
        lw ra,0x4C(sp)
        jr ra
         addiu sp,sp,0x50
    .endfunction
.endautoregion
