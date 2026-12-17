; Native indices 0/1/2 display 2/3/4 participants; all take the plural suffix.
.autoregion
    .align 4
    .func draw_player_suffix
        la t2,player_suffix_cells
        addiu sp,sp,-0x30
        sw ra,0x2C(sp)
        lw t3,0(t2)
        sw t3,0(sp)
        sw t0,4(sp)
        sh a1,8(sp)
        sh a2,10(sp)
        sh zero,12(sp)
        sh zero,14(sp)
        lw t3,4(t2)
        sw t3,0x10(sp)
        sw t3,0x14(sp)
        move a0,sp
        addiu a1,sp,0x10
        move a2,zero
        jal 0x0882FF98
         move a3,zero
        lw ra,0x2C(sp)
        jr ra
         addiu sp,sp,0x30
    .endfunction
    .align 4
    player_suffix_cells:
        .include "player_count_layout.inc"
.endautoregion
