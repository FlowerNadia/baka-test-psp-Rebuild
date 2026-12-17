; Keep the validated basic-space renderer unchanged. Equipment needs a wider
; native frame, centered on the same tile anchor, with an independently clamped
; pointer when the panel shifts at a screen edge.
.autoregion
    .align 4
    .func layout_equipment_popup_frame
        addiu sp,sp,-0x20
        sw ra,0x1C(sp)
        sw a0,0x18(sp)
        sw a1,0x14(sp)
        lbu a0,2(s0)
        jal 0x08841150
         nop
        sltiu t0,v0,10
        beqz t0,@@equipment
         nop
        lw a0,0x18(sp)
        lw a1,0x14(sp)
        lw ra,0x1C(sp)
        addiu sp,sp,0x20
        li t0,-1
        sw t0,0x2C(sp)
        j layout_board_panel_frame
         nop
      @@equipment:
        ; Original 146px frame center = s3+73, target pointer left = s3+67.
        addiu t3,s3,67
        addiu s3,s3,-((EQUIPMENT_CONTENT_WIDTH-130)/2)
        li t0,4
        slt t1,s3,t0
        movn s3,t0,t1
        li t0,392-EQUIPMENT_CONTENT_WIDTH-16
        slt t1,t0,s3
        movn s3,t0,t1
        addiu t0,s3,8
        slt t1,t3,t0
        movn t3,t0,t1
        addiu t0,s3,EQUIPMENT_CONTENT_WIDTH-4
        slt t1,t0,t3
        movn t3,t0,t1
        lw a0,0x18(sp)
        addiu a0,a0,-105
        li t0,4
        slt t1,a0,t0
        movn a0,t0,t1
        li t0,194
        slt t1,t0,a0
        movn a0,t0,t1
        lw ra,0x1C(sp)
        addiu sp,sp,0x20
        sw s3,0x20(sp)
        sw a0,0x24(sp)
        sw zero,0x28(sp)
        sw t3,0x2C(sp)
        li a1,EQUIPMENT_CONTENT_WIDTH
        li a2,30
        jr ra
         sll a0,a0,16
    .endfunction

    .align 4
    .func equipment_popup_pointer
        lw t1,0x2C(sp)
        bltz t1,@@basic
         nop
        sll a1,t1,16
        addiu a2,s4,64
        jr ra
         sll a2,a2,16
      @@basic:
        j board_panel_pointer_y
         nop
    .endfunction
.endautoregion
