; A special card title is a 120x14 2bpp bitmap, centered before insertion.
; Called with the stock glyph callback ABI. Ordinary glyphs tail-call t3.
.autoregion
    .align 4
    card_title_bitmap_table:
    .word global_card_title_0, global_card_title_1, global_card_title_2, global_card_title_3
    .word global_card_title_4, global_card_title_5, global_card_title_6, global_card_title_7
    .word global_card_title_8, global_card_title_9, global_card_title_10, global_card_title_11
    .word global_card_title_12, global_card_title_13, global_card_title_14, global_card_title_15
    .word global_card_title_16, global_card_title_17, global_card_title_18, global_card_title_19
    .word global_card_title_20, global_card_title_21, global_card_title_22, global_card_title_23
    .word global_card_title_24, global_card_title_25, global_card_title_26, global_card_title_27
    .word global_card_title_28, global_card_title_29, global_card_title_30, global_card_title_31
    .word global_card_title_32, global_card_title_33, global_card_title_34, global_card_title_35

    .func draw_font_grid_glyph
        addiu t4,a0,-0x2100
        sltiu t5,t4,36
        beqz t5,@@ordinary
         nop
        sll t4,t4,2
        li t5,card_title_bitmap_table
        addu t4,t4,t5
        lw t4,0(t4)
        addiu t0,t0,-120
        sra t0,t0,1
        li t5,14
      @@row:
        li t6,30
      @@pixel_group:
        lbu t7,0(t4)
        andi t8,t7,3
        andi t9,t7,12
        sll t9,t9,2
        or t8,t8,t9
        sb t8,0(a2)
        srl t7,t7,4
        andi t8,t7,3
        andi t9,t7,12
        sll t9,t9,2
        or t8,t8,t9
        sb t8,1(a2)
        addiu t4,t4,1
        addiu a2,a2,2
        addiu t6,t6,-1
        bnez t6,@@pixel_group
         nop
        addu a2,a2,t0
        addiu t5,t5,-1
        bnez t5,@@row
         nop
        jr ra
         nop
      @@ordinary:
        jr t3
         nop
    .endfunction
.endautoregion
