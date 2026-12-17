; Retain the original slot, role, portrait, character lookup, position and fade.
.autoregion
    .align 4
    .func draw_selection_name
        addiu sp,sp,-0x40
        sw ra,0x3C(sp)
        sw s0,0x38(sp)
        sw s1,0x34(sp)
        sw s2,0x30(sp)
        sw s3,0x2C(sp)
        srl t2,a1,16
        addiu t2,t2,-34
        li t3,18
        divu t2,t3
        mflo t2
        sll t2,t2,3
        la t3,selection_name_tails
        addu s0,t2,t3
        move s1,a2
        move s2,a3
        move s3,t1
        sw a1,0(sp)
        sw t1,4(sp)
        sh a2,8(sp)
        sh a3,10(sp)
        sh zero,12(sp)
        sh zero,14(sp)
        li t2,66
        sh t2,0x10(sp)
        sh t2,0x14(sp)
        li t2,18
        sh t2,0x12(sp)
        sh t2,0x16(sp)
        move a0,sp
        addiu a1,sp,0x10
        move a2,zero
        jal 0x0882FF98
         move a3,zero
        lhu t2,4(s0)
        beq t2,zero,@@done
         nop
        lw t3,0(s0)
        sw t3,0(sp)
        sw s3,4(sp)
        addiu t3,s1,66
        sh t3,8(sp)
        sh s2,10(sp)
        sh t2,0x10(sp)
        sh t2,0x14(sp)
        move a0,sp
        addiu a1,sp,0x10
        move a2,zero
        jal 0x0882FF98
         move a3,zero
      @@done:
        lw s3,0x2C(sp)
        lw s2,0x30(sp)
        lw s1,0x34(sp)
        lw s0,0x38(sp)
        lw ra,0x3C(sp)
        jr ra
         addiu sp,sp,0x40
    .endfunction
    .align 4
    selection_name_tails:
        ; Inactive legacy layout retained to preserve later PR allocations.
        .dh 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0
        .dh 439,184,3,0
        .dh 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0
.endautoregion
