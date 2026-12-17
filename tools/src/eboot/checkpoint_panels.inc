; Appended after existing injected functions to preserve their allocations.
.autoregion
    .align 4
    .func layout_checkpoint_label
        addiu a2,a2,-32 ; 32 - half of the 128px destination width.
        li t2,0x42100000 ; Star half-height, 36px at unit camera scale.
        mtc1 t2,f13
        mul.s f13,f12,f13
        trunc.w.s f13,f13
        mfc1 t2,f13
        addu a3,a3,t2
        jr ra
         addiu a3,a3,16
    .endfunction

    .align 4
    .func draw_checkpoint_label
        addiu sp,sp,-0x10
        sw ra,0xC(sp)
        swc1 f12,8(sp)
        li t1,0x3F800000
        mtc1 t1,f12 ; Use source pixels 1:1 at every camera zoom.
        jal 0x088245F0
         nop
        lwc1 f12,8(sp)
        lw ra,0xC(sp)
        jr ra
         addiu sp,sp,0x10
    .endfunction
.endautoregion
