; Keep the native notice preparation, font, frame style and fade/input state.
; Only this exact New Subject / subject / Subject updated! record is replaced.
.autoregion
    .align 4
    .func dispatch_subject_notice
        lbu t1,3(a0)
        li t2,1
        bne t1,t2,@@ordinary
         lhu t1,0x18(a0)
        li t2,104
        bne t1,t2,@@ordinary
         lhu t1,0x1A(a0)
        addiu t1,t1,-105
        sltiu t1,t1,23
        beqz t1,@@ordinary
         lhu t1,0x1C(a0)
        li t2,128
        bne t1,t2,@@ordinary
         lbu t1,0x20(a0)
        bnez t1,@@ordinary
         nop
        j draw_subject_notice
         nop
      @@ordinary:
        addiu sp,sp,-0x20
        sw s4,0x10(sp)
        j 0x0885811C
         nop
    .endfunction

    .align 4
    .func draw_subject_notice
        addiu sp,sp,-0x60
        sw ra,0x5C(sp)
        sw s0,0x58(sp)
        sw s1,0x54(sp)
        sw s2,0x50(sp)
        sw s3,0x4C(sp)
        sw s4,0x48(sp)
        sw s5,0x44(sp)
        sw s6,0x40(sp)
        sw s7,0x3C(sp)
        move s0,a0
        move s1,a1 ; Original screen center X.
        move s2,a2 ; Original screen center Y.
        srl t1,a3,24
        lhu t2,4(s0)
        multu t1,t2
        mflo t1
        li t2,255
        divu t1,t2
        mflo t1
        sll t1,t1,24
        li t2,0xFFFFFF
        and s7,a3,t2
        or s7,s7,t1
        move s3,zero
        move s4,zero ; Widest proportional row.
      @@measure_row:
        sll t1,s3,1
        addu t1,s0,t1
        lhu a1,0x18(t1)
        jal 0x088574B8
         move a0,zero
        move t1,v0
        li t2,0x08AEEFE8
        lw t2,0(t2) ; Same lt.bin font used by the native rasterizer.
        move t3,zero
        li t4,0xFFFE
        li t5,0xFFFF
      @@glyph:
        lhu t6,0(t1)
        beq t6,t4,@@row_measured
         nop
        beq t6,t5,@@row_measured
         li t7,92
        multu t6,t7
        mflo t7
        addu t7,t2,t7
        lbu t7,91(t7)
        nop ; LT advance already includes natural side bearings.
        sll t7,t7,1 ; Match vwf_eboot_menu's byte advance exactly.
        addu t3,t3,t7
        b @@glyph
         addiu t1,t1,2
      @@row_measured:
        sll t1,s3,2
        addu t1,sp,t1
        sw t3,0(t1)
        slt t1,s4,t3
        movn s4,t3,t1
        addiu s3,s3,1
        sltiu t1,s3,3
        bnez t1,@@measure_row
         nop

        ; Keep the HUD clear when the full row fits its 376px content band.
        ; Longer rows use the full viewport during this transient notice.
        srl t1,s4,1
        addiu t2,t1,16
        slt t3,s1,t2
        movn s1,t2,t3
        li t2,392
        li t3,376
        sltu t3,t3,s4
        li t4,472
        movn t2,t4,t3
        subu t2,t2,t1
        slt t3,t2,s1
        movn s1,t2,t3
        jal 0x08822FA4
         li a0,55
        li t1,0x0893A920
        lw a0,0x370(t1)
        addiu a0,a0,12
        move a1,zero
        jal 0x0882FA58
         move a2,zero
        srl t1,s4,1
        subu a1,s1,t1
        addiu a1,a1,-8
        addiu a2,s2,-35 ; Three original 18px rows, plus native 8px inset.
        move a0,zero
        move a3,s4
        li t0,54
        jal 0x0883C0A8
         move t1,s7

        lhu s5,0x10(s0)
        jal 0x08822FA4
         move a0,s5
        sll t1,s5,4
        li t2,0x0893A920
        addu t1,t1,t2
        lw a0,0(t1)
        addiu a0,a0,12
        move a1,zero
        jal 0x0882FA58
         move a2,zero
        move s3,zero
      @@draw_row:
        sll t1,s3,2
        addu t1,sp,t1
        lw s5,0(t1)
        sll t1,s3,4
        sll t2,s3,1
        addu s6,t1,t2 ; Source row V = row * 18.
        sh zero,0x10(sp)
        sh s6,0x12(sp)
        sw s7,0x14(sp)
        srl t1,s5,1
        subu t1,s1,t1
        sh t1,0x18(sp)
        addiu t1,s2,-27
        addu t1,t1,s6
        sh t1,0x1A(sp)
        sh s5,0x20(sp)
        li t1,18
        sh t1,0x22(sp)
        sh s5,0x24(sp)
        sh t1,0x26(sp)
        addiu a0,sp,0x10
        addiu a1,sp,0x20
        move a2,zero
        jal 0x0882FF98
         move a3,zero
        addiu s3,s3,1
        sltiu t1,s3,3
        bnez t1,@@draw_row
         nop
        lw s7,0x3C(sp)
        lw s6,0x40(sp)
        lw s5,0x44(sp)
        lw s4,0x48(sp)
        lw s3,0x4C(sp)
        lw s2,0x50(sp)
        lw s1,0x54(sp)
        lw s0,0x58(sp)
        lw ra,0x5C(sp)
        jr ra
         addiu sp,sp,0x60
    .endfunction
.endautoregion
