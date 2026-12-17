.autoregion
    .align 4
    .func draw_storage_warning
        li t0,0x0895B940
        lbu t0,0x5E(t0)
        li t1,6
        beq t0,t1,@@translated
         nop
        li t1,7
        beq t0,t1,@@translated
         nop
        li t1,11
        beq t0,t1,@@translated
         nop
        j 0x08887FDC
         nop
      @@translated:
        addiu sp,sp,-0x40
        sw ra,0x3C(sp)
        sw s0,0x38(sp)
        sw s1,0x34(sp)
        sw s2,0x30(sp)
        sw s3,0x2C(sp)
        move s0,a0
        li a0,4
        jal 0x08822FA4
         nop
        li t0,0x0893A920
        lw a0,0x40(t0)
        addiu a0,a0,12
        move a1,zero
        jal 0x0882FB00
         move a2,zero
        li s1,ui_warning_quads
        li s3,240
        li t0,0x0895B940
        lbu t0,0x5E(t0)
        li t1,7
        beq t0,t1,@@loading
         nop
        li t1,11
        bne t0,t1,@@ready
         nop
        li s1,ui_saving_warning_quads
        b @@ready
         li s3,96
      @@loading:
        li s1,ui_loading_warning_quads
        li s3,80
      @@ready:
        li s2,3
      @@line:
        lhu t0,2(s1)
        sh t0,0(sp)
        sh t0,4(sp)
        li t0,16
        sh t0,2(sp)
        sh t0,6(sp)
        lhu t0,0(s1)
        sh t0,8(sp)
        sh s3,10(sp)
        sw s0,12(sp)
        lw t0,4(s1)
        sw t0,16(sp)
        li t0,0xFFFF
        sh t0,20(sp)
        sh zero,22(sp)
        addiu a0,sp,8
        move a1,sp
        move a2,zero
        jal 0x0882FF98
         move a3,zero
        addiu s1,s1,8
        li s3,240
        addiu s2,s2,-1
        bnez s2,@@line
         nop
        lw s2,0x30(sp)
        lw s3,0x2C(sp)
        lw s1,0x34(sp)
        lw s0,0x38(sp)
        lw ra,0x3C(sp)
        jr ra
         addiu sp,sp,0x40
    .endfunction
.endautoregion
