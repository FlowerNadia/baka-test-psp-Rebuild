; Basic board-space panels use the native 130px content band and font 9.
; Metrics are generated from the workbook and actual font14 pixel bounds.
.autoregion
    .align 4
    .func board_panel_header_offsets
        sll t1,s3,2
        li t2,global_board_panel_metrics
        addu t2,t2,t1
        lh a0,0(t2)
        lh t1,2(t2)
        addiu a0,a0,-2 ; The original caller adds its 2px inset afterward.
        li v1,-99
        subu v1,v1,t1
        jr ra
        nop
    .endfunction

    .func queue_board_panel_description
        sll t1,a2,2
        li t2,global_board_panel_metrics
        addu t2,t2,t1
        lh t1,2(t2)
        subu t0,t0,t1
        j 0x08857758
        nop
    .endfunction

    ; Called from the panel draw routine while s0 still holds the tile state.
    ; Preserve a1, which is either the frame width or the pointer's X value.
    .func board_panel_height_delta
        addiu sp,sp,-16
        sw ra,0(sp)
        sw a1,4(sp)
        lbu a0,2(s0)
        jal 0x08841150
        nop
        sltiu t1,v0,10
        beqz t1,@@ordinary_equipment
        nop
        sll t1,v0,2
        li t2,global_board_panel_metrics
        addu t2,t2,t1
        lh v0,2(t2)
        b @@return
        nop
      @@ordinary_equipment:
        move v0,zero
      @@return:
        lw a1,4(sp)
        lw ra,0(sp)
        jr ra
        addiu sp,sp,16
    .endfunction

    .func layout_board_panel_frame
        addiu sp,sp,-16
        sw ra,0(sp)
        sw a0,4(sp)
        jal board_panel_height_delta
        nop
        lw a0,4(sp)
        lw ra,0(sp)
        addiu sp,sp,16
        ; Keep the 146px frame and its downward pointer inside the viewport.
        li t1,4
        slt t2,s3,t1
        movn s3,t1,t2
        li t1,330
        slt t2,t1,s3
        movn s3,t1,t2
        addiu a0,a0,-105
        subu a0,a0,v0
        li t1,4
        slt t2,a0,t1
        movn a0,t1,t2
        li t1,194
        subu t1,t1,v0
        slt t2,t1,a0
        movn a0,t1,t2
        sw s3,0x20(sp)
        sw a0,0x24(sp)
        sw v0,0x28(sp)
        addiu a2,v0,30
        sll a0,a0,16
        jr ra
        nop
    .endfunction

    .func board_panel_pointer_y
        lw t1,0x28(sp)
        addiu a2,s4,64
        addu a2,a2,t1
        sll a2,a2,16
        jr ra
        nop
    .endfunction

    .func draw_board_panel_text
        lw a1,0x20(sp)
        lw a2,0x24(sp)
        lw t1,0x28(sp)
        addiu a1,a1,8
        addiu a2,a2,105
        addu a2,a2,t1
        j 0x08858114
        nop
    .endfunction
.endautoregion
