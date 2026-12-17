; Outline the complete joined footer before drawing either foreground strip.
; This keeps the edge black regardless of the current CLUT and avoids a seam
; where the second strip's outline could paint over the first strip's letters.
.autoregion
    .align 4
    .func draw_copyright_outline
        li t2,28
        bne a0,t2,@@original
         lui t2,0xFF00
        and t2,t0,t2
        beq t2,zero,@@original
         nop
        addiu sp,sp,-0x30
        sw ra,0x2C(sp)
        sw s0,0x28(sp)
        sw s1,0x24(sp)
        sw s2,0x20(sp)
        sw s3,0x1C(sp)
        sw s4,0x18(sp)
        sw s5,0x14(sp)
        move s0,a1
        move s1,a2
        move s2,a3
        move s3,t0
        la s4,copyright_outline_offsets
        li s5,8
      @@offset:
        li a0,28
        lb t2,0(s4)
        lb t3,1(s4)
        addu a1,s0,t2
        addu a2,s1,t3
        move a3,s2
        lui t2,0xFF00
        jal 0x08823374
         and t0,s3,t2
        li a0,29
        lb t2,0(s4)
        lb t3,1(s4)
        addiu a1,s0,256
        addu a1,a1,t2
        addu a2,s1,t3
        move a3,s2
        lui t2,0xFF00
        jal 0x08823374
         and t0,s3,t2
        addiu s5,s5,-1
        bne s5,zero,@@offset
         addiu s4,s4,2
        li a0,28
        move a1,s0
        move a2,s1
        move a3,s2
        jal 0x08823374
         move t0,s3
        ; Only the title screen's first copyright-strip call gets the badge.
        ; The screenshot footer shares this wrapper and must keep its layout.
        lw t2,0x2C(sp)
        li t3,0x088807A4
        bne t2,t3,@@restore
         nop
        ; Tile {UV, color, XY}, Rect {source size, destination size}.
        ; Reuse the resident atlas already bound by the native footer draw.
        li t2,0x00B00000
        sw t2,0(sp)
        sw s3,4(sp)
        li t2,0x00080196
        sw t2,8(sp)
        li t2,0x00100040
        sw t2,0x0C(sp)
        sw t2,0x10(sp)
        move a0,sp
        addiu a1,sp,0x0C
        move a2,zero
        move a3,zero
        jal 0x0882FF98
         nop
      @@restore:
        lw s5,0x14(sp)
        lw s4,0x18(sp)
        lw s3,0x1C(sp)
        lw s2,0x20(sp)
        lw s1,0x24(sp)
        lw s0,0x28(sp)
        lw ra,0x2C(sp)
        jr ra
         addiu sp,sp,0x30
      @@original:
        j 0x08823374
         nop
    .endfunction
    copyright_outline_offsets:
        .db -1,-1, 0,-1, 1,-1, -1,0, 1,0, -1,1, 0,1, 1,1
.endautoregion
