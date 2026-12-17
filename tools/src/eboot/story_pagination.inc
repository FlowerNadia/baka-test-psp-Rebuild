; Preserve persistent read/skip flags when the script adds continuation IDs.
; Both original entry delay-slot LUIs and their PRX relocations stay intact.
.autoregion
    .align 4
    .func read_story_message_flag
        li t9,0x0881A4E4
        b map_story_message_flag
         nop
    .endfunction
    .func write_story_message_flag
        li t9,0x0881A56C
        b map_story_message_flag
         nop
    .endfunction
    .func map_story_message_flag
        andi a0,a0,0xFFFF
        li t0,0x08AEEB78
        lhu t0,4(t0)
        sltiu t1,t0,85
        beqz t1,@@resume
         nop
        sll t1,t0,1
        addu t0,t0,t1
        sll t0,t0,2
        li t1,0x08931090
        addu t0,t0,t1
        lhu t2,6(t0) ; original message count
        sltu t1,a0,t2
        bnez t1,@@resume
         nop
        li t0,0x08AEEB38 ; script_state + C88, resident index header
        lw t0,0(t0)
        beqz t0,@@resume
         nop
        lw t3,4(t0)
        sltu t1,a0,t3
        beqz t1,@@resume
         nop
        lw t4,8(t0)
        lw t5,12(t0)
        sll t5,t5,5
        addu t0,t0,t4
        addu t0,t0,t5 ; metadata after choice groups
        lw t4,0(t0)
        li t5,0x47504B42 ; BKPG
        bne t4,t5,@@resume
         nop
        lhu t4,4(t0)
        bne t4,t2,@@resume
         nop
        subu t3,t3,t2
        lhu t4,6(t0)
        bne t4,t3,@@resume
         nop
        subu t1,a0,t2
        sll t1,t1,1
        addu t0,t0,t1
        lhu t1,8(t0)
        sltu t3,t1,t2
        beqz t3,@@resume
         nop
        move a0,t1
      @@resume:
        ; Replay the replaced prologue instruction. a1 still holds the
        ; original relocated LUI from the hook's preserved delay slot.
        jr t9
         addiu sp,sp,-0x10
    .endfunction
.endautoregion
