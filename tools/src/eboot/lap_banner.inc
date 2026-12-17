; Original caller's SP[0] is the lap count. Keep the original digit quads,
; digit timing, colors, bank 74/75 flash, and bonus notice intact. English
; caption slices share their first slice's native bounce Y to keep glyphs whole.
.autoregion
    .align 4
    .func draw_lap_caption_piece
        li t2,278
        bne a0,t2,@@draw
         nop
        li t2,0x00A60036 ; Two instructions: keep the full load outside the slot.
        bne a1,t2,@@caption_y
         nop
        ; 0x44..0x4F are unused in this caller's original 0x50-byte frame.
        sw a3,0x44(sp)
      @@caption_y:
        lw a3,0x44(sp)
        lbu t2,0(sp)
        li t3,1
        beq t2,t3,@@draw
         nop
        li t2,0x00A60036
        beq a1,t2,@@first
         nop
        li t2,0x00A6006E
        bne a1,t2,@@draw
         nop
        li a1,0x01900198 ; Plural second cell U408/V400.
        b @@draw
         nop
      @@first:
        li a1,0x00A60116 ; Plural first cell U278/V166.
      @@draw:
        j 0x08823494
         nop
    .endfunction
.endautoregion
