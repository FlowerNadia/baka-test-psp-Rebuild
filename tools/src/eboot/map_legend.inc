; Only the map legend's text call is redirected. Marker drawing, 18px row
; spacing, native panel and fade stay on their original paths.
.autoregion
    .align 4
    .func draw_map_legend_label
        srl t2,a1,16
        addiu t2,t2,-112
        li t3,10
        divu t2,t3
        mflo t2
        sll t2,t2,3
        la t3,map_legend_cells
        addu t2,t2,t3
        addiu sp,sp,-0x30
        sw ra,0x2C(sp)
        lw t3,0(t2)
        sw t3,0(sp)
        sw t1,4(sp)
        sh a2,8(sp)
        addiu a3,a3,-1 ; Keep the original row center with a 12px cell.
        sh a3,10(sp)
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
    map_legend_cells:
        .include "map_legend_layout.inc"
.endautoregion
