; Backlog uses the original 92px cards. Its text geometry must not inherit
; changes to the ordinary dialogue window's origin or row spacing.
BACKLOG_LABEL_Y equ 171
BACKLOG_BODY_Y equ 199
BACKLOG_ROW_STEP equ 20
BACKLOG_ROWS equ 3
BACKLOG_DRAW_MARKER equ 0xB10C
BACKLOG_VOICE_GAP equ 6

.autoregion
    .align 4
    .func draw_backlog_label
        addiu sp,sp,-0x20
        sw ra,0x1C(sp)
        sw s0,0x18(sp)
        li t0,0x08AEDEB0
        lh s0,0xC5A(t0)
        addiu t1,s0,BACKLOG_LABEL_Y-STORY_LABEL_Y
        sh t1,0xC5A(t0)
        jal 0x08807710
         nop
        li t0,0x08AEDEB0
        sh s0,0xC5A(t0)
        lw s0,0x18(sp)
        lw ra,0x1C(sp)
        jr ra
         addiu sp,sp,0x20
    .endfunction

    .func draw_backlog_body
        ; offset=1 skips the common label draw; the final argument is unused
        ; on that path and identifies this call to the two layout selectors.
        j 0x08808B80
         li t1,BACKLOG_DRAW_MARKER
    .endfunction

    .func select_dialogue_body_origin
        sh t1,6(sp) ; verified unused halfword in the native 0x30-byte frame
        li v0,BACKLOG_DRAW_MARKER
        beq t1,v0,@@backlog
         nop
        addiu a1,a1,STORY_ORIGIN_Y
        j 0x08808BE8
         nop
      @@backlog:
        addiu a1,a1,BACKLOG_BODY_Y
        j 0x08808BE8
         nop
    .endfunction

    .func select_dialogue_row_step
        lhu a2,6(sp) ; native s6 is reused by the inner tile loop
        li v0,BACKLOG_DRAW_MARKER
        beq a2,v0,@@backlog
         nop
        li a2,STORY_ROW_STEP
        j 0x08808D54
         nop
      @@backlog:
        li a2,BACKLOG_ROW_STEP
        j 0x08808D54
         nop
    .endfunction

    .func select_dialogue_row_limit
        lhu a0,6(sp)
        li v0,BACKLOG_DRAW_MARKER
        beq a0,v0,@@backlog
         nop
        slti a0,fp,STORY_ROWS
        b @@check
         nop
      @@backlog:
        slti a0,fp,BACKLOG_ROWS
      @@check:
        beqz a0,@@done
         nop
        j 0x08808C9C
         lh a0,0(sp) ; original branch-likely delay slot
      @@done:
        j 0x08808D6C
         nop
    .endfunction

    .func position_backlog_voice_icon
        ; The native caller supplies state in s0, card X in s2 and the
        ; circular texture slot in s7. Preserve v0 (voice playback status).
        addiu t0,s7,1
        sll t1,t0,3
        subu t1,t1,t0
        sll t1,t1,2
        addu t1,t1,s0
        addiu t1,t1,0x2FC
        lh t2,4(t1) ; native label alignment offset
        lw t3,0x14(t1) ; 512px-pitch, 18-row packed 4bpp name bitmap
        move a0,zero
        beqz t3,@@place
         li t4,255
      @@column:
        move t5,zero
        move t7,zero
      @@row:
        sll t6,t5,8
        addu t6,t6,t4
        addu t6,t6,t3
        lbu t8,0(t6)
        or t7,t7,t8 ; high nibble may be painted on a later scanline
        addiu t5,t5,1
        slti t6,t5,18
        bnez t6,@@row
         nop
        bnez t7,@@found
         nop
        addiu t4,t4,-1
        bgez t4,@@column
         nop
        b @@place
         nop
      @@found:
        sll a0,t4,1
        andi t7,t7,0xF0
        beqz t7,@@extent
         nop
        addiu a0,a0,1
      @@extent:
        ; Active VWF label quads advance by 16px in BOTH source and screen
        ; space (the patched instruction at 08807808). Source X therefore
        ; maps directly to screen X, despite the overlapping 18px quads.
        addiu a0,a0,1
      @@place:
        addu a0,a0,s2
        addu a0,a0,t2
        addiu a0,a0,63+BACKLOG_VOICE_GAP
        jr ra
         sll s3,a0,16 ; replay native X handoff; caller sign-extends s3
    .endfunction
.endautoregion
