; Scene 22 ranking names: keep the original character selection and tint.
.autoregion
    .align 4
    .func draw_ranking_name
        addiu sp,sp,-0x50
        sw ra,0x4C(sp)
        sw s0,0x48(sp)
        sw s1,0x44(sp)
        sw s2,0x40(sp)
        sw s3,0x3C(sp)
        sw s4,0x38(sp)
        move s1,a2
        move s2,a3
        move s3,t1
        andi t2,a1,0xFFFF
        srl t3,a1,16
        bnez a0,@@normal
         nop
        li t4,88
        divu t2,t4
        mflo t2
        li t4,22
        divu t3,t4
        mflo t3
        li s4,2
        b @@index
         li t5,0
      @@normal:
        addiu t2,t2,-264
        li t4,72
        divu t2,t4
        mflo t2
        li t4,18
        divu t3,t4
        mflo t3
        addiu s1,s1,-28
        li s4,1
        li t5,16
      @@index:
        sll t4,t3,1
        addu t3,t3,t4
        addu t2,t2,t3
        sll t3,t2,4
        sll t2,t2,3
        addu t2,t2,t3
        la s0,ranking_name_cells
        addu s0,s0,t2
        addu s0,s0,t5
      @@draw:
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
        li t2,16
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
        bgtz s4,@@draw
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
    ranking_name_cells:
        .include "ranking_name_layout.inc"
.endautoregion
