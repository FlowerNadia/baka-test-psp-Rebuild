.autoregion
    .align 4
    .func checkpoint_label_uv
        li t1,4
        divu a0,t1
        mfhi a1
        mflo t1
        sll a1,a1,7 ; column * 128
        nop
        sll t2,t1,2
        addu t2,t2,t1
        sll t2,t2,3
        sll t1,t1,1
        addu t1,t1,t2 ; row * 42
        sll t1,t1,16
        or a1,a1,t1
        jr ra
         nop
    .endfunction

    .func draw_move_unit
        lbu t1,0x24(s2)
        lbu t2,0x23(s2)
        subu t1,t1,t2
        li t2,1
        bne t1,t2,@@draw
         nop
        li a0,262
      @@draw:
        j 0x08823374
         nop
    .endfunction

.endautoregion
