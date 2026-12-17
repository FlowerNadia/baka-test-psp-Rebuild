.align 4
.definelabel sale_native_bind_offsets,0x0882FA58
.importobj "tools/src/pr/generated/sale_ui.o"
.func draw_sale_label
    addiu sp,sp,-0x20
    sw ra,0x1C(sp)
    sw t0,16(sp) ; SNC fifth argument -> GCC o32 stack argument.
    jal sale_label_c
     nop
    lw ra,0x1C(sp)
    jr ra
     addiu sp,sp,0x20
.endfunction
.func draw_sale_row_strip
    addiu sp,sp,-0x20
    sw ra,0x1C(sp)
    sw t0,16(sp)
    sw t1,20(sp)
    jal sale_row_strip_c
     nop
    lw ra,0x1C(sp)
    jr ra
     addiu sp,sp,0x20
.endfunction
.func draw_sale_star
    addiu sp,sp,-0x30
    sw ra,0x2C(sp)
    sw a0,0x10(sp)
    sw a1,0x14(sp)
    sw a2,0x18(sp)
    sw a3,0x1C(sp)
    sw t0,0x20(sp)
    jal 0x08842098
     move a0,s4 ; Original sale row's tile ID, preserved by the caller.
    sll t2,v0,2
    li t3,248
    subu t2,t3,t2
    lw t3,0x14(sp)
    subu t3,t3,t2
    sra t3,t3,3 ; Ordinal in the native, color-ordered star sequence.
    li t4,5
    sltiu t2,v0,6
    beqz t2,@@two_rows
     lw a2,0x18(sp)
    move t4,v0
    b @@position
     addiu a2,a2,4
  @@two_rows:
    sltiu t2,t3,5
    bnez t2,@@first_row
     nop
    addiu t4,v0,-5
    addiu t3,t3,-5
    b @@position
     addiu a2,a2,9
  @@first_row:
    addiu a2,a2,-1
  @@position:
    sll t4,t4,2
    li a1,268 ; Center 269, with native 10px stars and 8px pitch.
    subu a1,a1,t4
    sll t3,t3,3
    addu a1,a1,t3
    lw a0,0x10(sp)
    lw a3,0x1C(sp)
    jal 0x08823374
     lw t0,0x20(sp)
    lw ra,0x2C(sp)
    jr ra
     addiu sp,sp,0x30
.endfunction
.include "../pr/generated/sale_data.inc"
