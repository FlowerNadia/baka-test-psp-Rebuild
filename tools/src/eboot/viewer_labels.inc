; Two existing native sprite calls enter here with their original name/motion IDs.
.align 4
.func draw_viewer_label
    li t2,162
    bne a0,t2,@@motion
     li t2,26
    divu a1,t2
    mflo t2
    sltiu t3,t2,9
    bnez t3,@@draw
     nop
    b @@original
     nop
  @@motion:
    li t2,163
    bne a0,t2,@@original
     andi t2,a1,0xFFFF
    li t3,50
    divu t2,t3
    mflo t2
    srl t3,a1,20
    sll t4,t3,2
    addu t3,t3,t4
    addu t2,t2,t3
    sltiu t3,t2,8
    beqz t3,@@original
     nop
    addiu t2,t2,9
  @@draw:
    sll t2,t2,3
    la t3,viewer_label_cells
    addu t2,t2,t3
    addiu sp,sp,-0x30
    sw ra,0x2C(sp)
    lw t3,0(t2)
    sw t3,0(sp)
    sw t1,4(sp)
    lhu t3,6(t2)
    sh t3,8(sp)
    li t3,171
    sh t3,10(sp)
    lhu t3,4(t2)
    sh t3,12(sp)
    sh t3,16(sp)
    li t3,16
    sh t3,14(sp)
    sh t3,18(sp)
    move a0,sp
    addiu a1,sp,12
    move a2,zero
    jal 0x0882FF98
     move a3,zero
    lw ra,0x2C(sp)
    jr ra
     addiu sp,sp,0x30
  @@original:
    j 0x08823558
     nop
.endfunction
.align 4
viewer_label_cells:
    .include "viewer_label_cells.inc"
