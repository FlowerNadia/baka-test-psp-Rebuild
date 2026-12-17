; Original lookup, bank-66 bind and fade; two complete lines inside the
; tapered native plate. Original background and VS artwork stay intact.
.autoregion
    .align 4
    .func draw_battle_name
        addiu sp,sp,-0x50
        sw ra,0x4C(sp)
        sw s0,0x48(sp)
        sw s1,0x44(sp)
        sw s2,0x40(sp)
        sw s3,0x3C(sp)
        sw s4,0x38(sp)
        srl s0,a1,16
        addiu s0,s0,-162
        li t2,14
        divu s0,t2
        mflo s0
        sll s0,s0,4
        la t3,battle_name_line_uv
        addu s0,s0,t3
        move s1,a2
        addiu s2,a3,-6
        move s3,t1
        li s4,2
      @@line:
        lw t2,0(s0)
        sw t2,0(sp)
        sw s3,4(sp)
        lhu t2,6(s0)
        addu t2,s1,t2
        sh t2,8(sp)
        sh s2,10(sp)
        sh zero,12(sp)
        sh zero,14(sp)
        lhu t2,4(s0)
        sh t2,0x10(sp)
        sh t2,0x14(sp)
        li t2,14
        sh t2,0x12(sp)
        sh t2,0x16(sp)
        move a0,sp
        addiu a1,sp,0x10
        move a2,zero
        jal 0x0882FF98
         move a3,zero
        addiu s0,s0,8
        addiu s2,s2,12
        addiu s4,s4,-1
        bgtz s4,@@line
         nop
        lw s4,0x38(sp)
        lw s3,0x3C(sp)
        lw s2,0x40(sp)
        lw s1,0x44(sp)
        lw s0,0x48(sp)
        lw ra,0x4C(sp)
        jr ra
         addiu sp,sp,0x50
    .endfunction
    .align 4
    battle_name_line_uv:
        .include "battle_name_layout.inc"
.endautoregion
