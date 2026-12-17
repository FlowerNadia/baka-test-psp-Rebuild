.PSP
.relativeinclude on
.include "story_layout.inc"
.include "board_dialogue_layout.inc"
.include "setup_parameter_layout.inc"
.relativeinclude off
.open "1_extracted\\EBOOT.BIN","3_patched\\SYSDIR\\EBOOT.BIN",0x8804000-0xc0
  ; Clip-indexed subtitles after the engine accepts a resolved audio request.
  .org 0x088296AC :: jal subtitle_audio_guard-0x08804000 ; Existing R_MIPS_26.
  ; Original instruction was jalr a0 (no PRX relocation). Keep its loaded frame
  ; finisher as a0 and use an absolute resident target, then call it exactly once.
  .org 0x0882B12C :: jal subtitle_frame_guard
  ; PR gains a private 64 KiB subtitle tail. Allocation, read span and checksum
  ; span agree; later resources retain their own dynamically allocated pointers.
  .org 0x08819C8C :: lui a0,0xB
  .org 0x08957EA8 :: .word 0xB5800,0x16B
  ; Full translated battle HUD names, using the original character ID path.
  .org 0x088608D8 :: jal draw_battle_name-0x08804000 ; Existing R_MIPS_26.
  .org 0x08860904 :: jal draw_battle_name-0x08804000
  .org 0x08818DB4 :: jal draw_ranking_name-0x08804000 ; Existing R_MIPS_26.
  .org 0x08819074 :: jal draw_ranking_name-0x08804000
  .org 0x08877B20 :: jal draw_viewer_label-0x08804000 ; Existing R_MIPS_26.
  .org 0x08877B7C :: jal draw_viewer_label-0x08804000
  .org 0x08877B98 :: ori a2,zero,150 ; Shadow follows the character up 12px.
  .org 0x08877BC8 :: ori a2,zero,36
  .org 0x088517B8 :: jal draw_lap_caption_piece-0x08804000
  .org 0x08851844 :: jal draw_lap_caption_piece-0x08804000
  .org 0x0887C540 :: jal draw_map_legend_label-0x08804000
    .org 0x08879CEC :: jal draw_selection_name_lines-0x08804000 ; Existing R_MIPS_26.
    .org 0x08826AA4 :: jal draw_copyright_outline-0x08804000
    .org 0x08826ABC :: jal draw_copyright_outline-0x08804000
    .org 0x0888079C :: jal draw_copyright_outline-0x08804000
    .org 0x088807B4 :: jal draw_copyright_outline-0x08804000
  ; grouping macro, does nothing but allows grouping in code editor
  .macro .endorg :: .endmacro


  .definelabel func_08886344, 0x08886344 - 0x8804000 ; relocation fixup
  .definelabel memcpy_jak,    0x08892E20 - 0x8804000

  ; speaker name limit
  .org 0x08807808
      addiu      a0,a1,0x10
      li         a1,0x29
  .endorg

  ; speaker textbox limit
  ; claim enough stack space
  .org 0x08886708 :: addiu      sp,-0x200

  ; free claimed stack space
  .org 0x0888676C :: addiu      sp,0x200
  .org 0x08886798 :: addiu      sp,0x200
  .org 0x088867D8 :: addiu      sp,0x200

  ; fixup call
  .org 0x0888679C
      addiu      a1,sp,0x30     ; second arg now starts at new claimed space
      jal        func_08886344
       li         a2,0x20       ; new max speaker line size
      move       s2,v0
      addiu      a0,sp,0x30     ; first arg now starts at new claimed space
  .endorg

  ; Speaker textbox graphic enlargement

  ; The textbox is drawn in slices in the following
  ; arrangement (px -> pixel, s -> slice (8px each))
  ; with a 14px space in-between the sceen borders
  ;
  ;   62px    13s    32px          24s          62px
  ;  <---->  <--->  <---->  <--------------->  <---->
  ;   .----  -----  ---.
  ;  /  .--  -----  ----`-  -----------------  -,.
  ;  |  |                                       | \
  ;   \_\__  _____  ______  _________________  _/_/

  ; So let's make some defines
  TXTBX_START_POS  equ 14
  ENDS_SLICE_SIZE  equ 62
  NAME_SLICE_SIZE  equ 32
  SLICE_SIZE       equ 8

  ; Fit Hideyoshi's natural Latin label inside the band and its angled join.
  ; End the top band at X260, keeping the original 32px join and right edge.
  NAME_EXTRA_SLICE_COUNT equ 10
  NAME_SLICE_COUNT equ (13 + NAME_EXTRA_SLICE_COUNT)
  NAME_PX_SIZE     equ (SLICE_SIZE * NAME_SLICE_COUNT)
  ; Keep the right endpoint fixed while the name band grows.
  TEXT_SLICE_COUNT equ (24 - NAME_EXTRA_SLICE_COUNT)
  TEXT_PX_SIZE     equ (SLICE_SIZE * TEXT_SLICE_COUNT)

  ; Auto-calculate positions for the given slice counts
  TXTBX_START_X    equ TXTBX_START_POS
  NAME_SLICE_X     equ TXTBX_START_X  + ENDS_SLICE_SIZE
  NAME_END_X       equ NAME_SLICE_X   + NAME_PX_SIZE
  TEXT_SLICE_X     equ NAME_END_X     + NAME_SLICE_SIZE
  TXTBX_END_X      equ TEXT_SLICE_X   + TEXT_PX_SIZE

  ; Update the position table
  .org 0x08930990
      ;    | X pos         | Y pos |
      .dh    TXTBX_START_X ,  160 - STORY_FRAME_GROW
      .dh    NAME_SLICE_X  ,  160 - STORY_FRAME_GROW
      .dh    NAME_END_X    ,  160 - STORY_FRAME_GROW
      .dh    TEXT_SLICE_X  ,  186 - STORY_BODY_FRAME_GROW
      .dh    TXTBX_END_X   ,  186 - STORY_BODY_FRAME_GROW
  .endorg

  .org 0x089369B8
      .dh 62,110+STORY_FRAME_GROW,62,110+STORY_FRAME_GROW
      .dh 8,110+STORY_FRAME_GROW,8,110+STORY_FRAME_GROW
      .dh 32,110+STORY_FRAME_GROW,32,110+STORY_FRAME_GROW
      .dh 8,84+STORY_BODY_FRAME_GROW,8,84+STORY_BODY_FRAME_GROW
      .dh 62,84+STORY_BODY_FRAME_GROW,62,84+STORY_BODY_FRAME_GROW
  .endorg

  .org 0x08807790
      addiu a0,a2,STORY_LABEL_Y
  .endorg

  ; The game uses a "max x pos" to draw slices, update that too
  .org 0x088074E4 :: li     a3,NAME_PX_SIZE ; px size
  .org 0x0880750C :: li     a3,TEXT_PX_SIZE ; px size

  ; textbox line limit char
  .org 0x08804DC0
      li         a0,STORY_GRID_COLUMNS
  .endorg

  ; log textbox line limit char
  .org 0x08811CE0
      li         a2,STORY_GRID_COLUMNS
  .endorg


  ; letter spacing
  .org 0x08808D1C
      addiu      a0,a0,0x12
  .endorg

  .org 0x0880B138
      nop
  .endorg

  .org 0x0880B2D8
      nop
  .endorg

  .org 0x08808BE0
      j          select_dialogue_body_origin
  .endorg

  .org 0x08808D4C
      j          select_dialogue_row_step
  .endorg

  .org 0x08808D60
      j          select_dialogue_row_limit
       nop
  .endorg

  .org 0x08886A9C
      j          configure_story_grid
  .endorg

  ; checksum always true
  .org 0x0882B284
      li         v0,0x1
  .endorg

  ; jump to vwf
  .org 0x08886640
      jal        vwf_speaker
  .endorg


  .org 0x08886644
      nop
  .org 0x0888664C
      nop
  .endorg


  .org 0x08886BFC
      nop
  .org 0x08886C04
      nop
  .org 0x08886C18
      addu       a2,zero,a1 ; The VWF pen replaces the fixed column offset.
  .endorg


  .org 0x08886C34
      jal        vwf_text
  .endorg


  .org 0x0893CCC0
    .func vwf_speaker
        li         v0,0x5C
        mult       a0,v0
        mflo       a0
        addu       v0,a0,a1
        lbu        v0,0x5B(v0) ; load width from lt.bin
        nop ; LT advance includes the glyph's natural side bearings.
        beqz       s3,@@Lab2
         move       a0,v0
        lhu        a0,0x30(s5)
        addu       a2,a2,a0
        addu       a0,a0,v0
      @@Lab2:
        sh         a0,0x30(s5)
        jr         ra
         lhu        a0,0x0(s0)
    .endfunction

    .func vwf_text
        li         v0,0x5C
        mult       s6,v0
        mflo       a0
        addu       v0,a0,a1
        lbu        v0,0x5B(v0) ; load width from lt.bin
        lbu        a0,0x0(s1)
        beqz       a0,@@Lab1
         move       a0,v0
        lhu        a0,0x20(s1)
        addu       a2,a2,a0
        addu       a0,a0,v0
      @@Lab1:
        sh         a0,0x20(s1)
        jr         ra
         move       a0,s6
    .endfunction


    .func vwf_boardgame
      ; Recompute this line's pen from its own glyph prefix. A shared cursor
      ; corrupts placement when the two speakers reveal characters alternately.
      ; Offsets are bytes in the native 4bpp 256x14 strip.
      lbu t4,0xD(s1)
      sll t5,t4,1
      subu t5,a2,t5
      lhu s0,0(a2)
      move v1,zero
    @@prefix:
      beqz t4,@@place
      nop
      lhu t6,0(t5)
      li t7,9
      bgt t6,0xCF,@@advance
      nop
      li t0,@vwfBoardGameTable
      addu t0,t0,t6
      lbu t7,0(t0)
    @@advance:
      addu v1,v1,t7
      addiu t5,t5,2
      addiu t4,t4,-1
      b @@prefix
      nop
    @@place:
      lbu a0,0xE(s1)
      li a1,BOARD_LINE_STRIDE
      multu a0,a1
      mflo a0
      addu a0,a0,v1
      lw a2,0x48(s1)
      jr ra
      nop
    .endfunction


    .func board_visible_rows
      lbu a0,0xE(s1)
      sltiu a1,a0,BOARD_BODY_ROWS+1
      bnez a1,@@done
      nop
      li a0,BOARD_BODY_ROWS
    @@done:
      jr ra
      nop
    .endfunction

    .func vwf_eboot_menu
      ;a0 is curChar
      ;a2 is curOutputPointer
      ;t0 is pointer to font table
      ;s1 is a counter for the cur offset

      bne        t0, 0x99AA000,@@lbl_fallback; lt.bin address
      nop
      li         v0,0x5C
      mult       a0,v0
      mflo       t6
      addu       v0,t6,t0
      lbu        v0,0x5B(v0) ; load width from lt.bin
      nop ; Share the LT advance used by body and speaker rendering.
      b          @@lbl_end
      nop

      @@lbl_fallback:
      li    v0,0x0009
      bgt   a0, 0x00CF,@@lbl_end ; Table length check
      nop

      li    v0,@vwfBoardGameTable
      addu  v0,a0,v0     ;
      lbu	v0,0x0(v0)   ;Load offset for cur char




      @@lbl_end:
      addu       a2,a2,s1
      addu       s1,s1,v0
      ;Calculation for extra offset of curLine
      ;s2 is curLine, fp is offset per line
      mult       s2,fp
      mflo       v0 ;2 Instruction delay before access
      nop
      nop
      mult       v0,s3 ;param_6
      mflo       v0 ;2 Instruction delay before access
      nop
      nop
      sra        v0,v0,1
      addu       a2,a2,v0


      jr         ra
      nop
    .endfunction


    ;208 entries (0x00CF)
    @vwfBoardGameTable:
    ;Option 1, spacing
    .db 3,3,3,2,2,2,2,2,5,4,3,2,2,2,3,3,7,7,4,4,4,5,5,7,5,5,6,6,7,4,7,7,6,3,2,7,6,2,2,3,3,3,3,3,3,3,3,3,3,3,3,4,4,3,3,3,3,3,3,6,5,5,5,5,6,6,5,5,6,6,6,5,6,5,2,3,3,6,5,5,4,5,7,6,5,5,6,5,7,7,6,7,6,7,7,7,7,7,7,7,7,6,6,7,7,3,3,6,5,5,5,5,5,5,5,5,6,6,6,7,7,6,5,6,5,6,4,5,6,6,6,6,7,6,6,6,5,6,6,7,5,4,5,4,4,4,5,3,5,5,5,5,5,5,6,5,5,4,5,5,4,4,5,5,2,3,5,4,6,4,5,4,5,4,4,5,5,5,7,5,5,5,4,4,4,4,4,3,4,4,2,3,4,2,5,4,4,4,4,3,4,3,4,5,6,4,4,4,6,6,5,6,5,6,6,7,6,6,7,6,6,6,5,6,6,6,6,6,6,6,5,5,7,7,7,7,6,6,6,7,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,7,6,6,6,6,7,7,6,6,6,6,6,6,6,6,6,6,7,6,6,6,6,6,5,6,6,6,5,7,6

    .func mapSelectMethod
      li	s1,0x0
      addiu	sp,sp,-0x20
      sw	ra,0x00(sp)
      sw	a0,0x04(sp)
      sw	a1,0x08(sp)
      sw	a2,0x0C(sp)
      sw	v0,0x10(sp)
      ;Copy the output pointer into param2 ie a1
      move  a1,s6

      jal func1
      nop

      lw	ra,0x00(sp)
      lw	a0,0x04(sp)
      lw	a1,0x08(sp)
      lw	a2,0x0C(sp)
      lw	v0,0x10(sp)
      addiu	sp,sp,0x20
      j @postMapSelect
      nop
    .endfunction

    .func configure_story_grid
        andi       a0,a0,0xFF
        li         v0,22
        beq        a2,v0,@@check_rows
         nop
        li         v0,STORY_GRID_COLUMNS
        bne        a2,v0,@@resume
         nop
      @@check_rows:
        li         v0,3
        bne        a3,v0,@@resume
         nop
      @@apply:
        li         a2,STORY_GRID_COLUMNS
        li         a3,STORY_ROWS
        li         v0,0x08AEEB16
        sb         a2,0(v0)
        sb         a3,1(v0)
      @@resume:
        j          0x08886AA4
         nop
    .endfunction

    ; EBOOT-resident guards run safely during the initial asynchronous PR load.
    ; A scene-zero request or active scene bypasses all resident subtitle code.
    .align 4
    subtitle_frame_guard:
        li t0,0x089730B4
        lh t1,0(t0)
        beqz t1,@@native
         lh t1,2(t0)
        beqz t1,@@native
         nop
        j subtitle_frame
         nop
      @@native:
        jr a0
         nop

    .align 4
    subtitle_audio_guard:
        addiu t0,s0,-2
        sltiu t0,t0,2
        beqz t0,@@native
         nop
        li t0,0x089730B4
        lh t1,0(t0)
        beqz t1,@@native
         lh t1,2(t0)
        beqz t1,@@native
         nop
        j subtitle_start_wrapper
         move a3,s0
      @@native:
        j 0x088E0D68
         nop

    .if org() > 0x0893D3BC
        .error "VWF hooks exceed the reserved EBOOT region"
    .endif

    .notice "If this overruns 0x0893D3BC there's a problem (143905724)"
    .notice org()
    .notice org()

    .endorg


   ;Data Array for free play number of player selection rendering,
   ;loaded into ram on startup and never changed,
   ;.d16 doesn't work for reason so it uses .dh
  .org 0x8940918
     .dh 0x168+0x40
  .endorg
  .org 0x08940924
     .dh 0x168+0x40
  .endorg
  .org 0x08940930
    .dh 0x168+0x40
  .endorg
  .org 0x08940936
    .dh 0xF0+0x40
  .endorg
  .org 0x0894093C
    .dh 0xF0+0x40
  .endorg
  .org 0x08940942
    .dh 0xF0+0x40
  .endorg
  ;Patch more elements of the menu
  ;Bar in the middle
  .org 0x0887D860
    li	a3,0xDC+0x40;	li	a3,0xDC
  .endorg
  ; Center the complete English human-player counter at X273.
  .org 0x0887D874
    li a1,235
  .endorg
  ;
  .org 0x0887D894
    li a1,263
  .endorg
  .org 0x0887D898
    li a2,143
  .org 0x0887D8A0
    jal draw_player_suffix-0x08804000 ; Existing PRX R_MIPS_26.
  .endorg

  .org 0x0887D8E0
    addiu a0,a0,208
  .endorg

  .org 0x0887D930
    addiu a0,a0,324
  .endorg


  ;VWF hack for board game
  .org 0x0885D758
    addiu    a0,s4,0x0E ;	addiu    a0,s4,0x0C
  .endorg

  ;Extend the windows size a bit
  .org 0x0885DBA4
    li a1,BOARD_BOTTOM_MIDDLE_X+BOARD_BUBBLE_MIDDLE_WIDTH
  .endorg
  ; The top and bottom bubbles share the enlarged middle strip. Keep each
  ; end cap attached to that strip rather than leaving the top cap at its
  ; former Japanese width.
  .org 0x0885DB30
    li s1,BOARD_TOP_MIDDLE_X+BOARD_BUBBLE_MIDDLE_WIDTH
  .endorg

  .org 0x0885DC3C
    li a1,BOARD_BUBBLE_MIDDLE_WIDTH
  .endorg


  ;Make sure the display list for previous lines is bigger
  .org 0x0885D9FC
    li a0,BOARD_BODY_TILES
  .endorg
  ; Both completed and live body rows sample only their bounded texture strip.
  ; Names use the shared leaf renderer separately and retain their own width.
  .org 0x0885D994
    li s1,BOARD_BODY_TILES
  .endorg
  .org 0x0885DA08
    li a2,BOARD_BODY_TILES
  .endorg
  ; A trailing native newline advances the counter to row 3. It is not a
  ; third visible body row, so never sample another strip below the bubble.
  .org 0x0885D9D8
    jal board_visible_rows
  .endorg
  .org 0x0885DA28
    jal board_visible_rows
  .endorg

  ; The three-row subject notification uses proportional 18px lettering.
  ; Its Japanese character-count centering cannot describe the English rows.
  .org 0x08858114
    j dispatch_subject_notice
    nop
  .endorg

  ; Mirror the enlarged name band: keep both ends on the 480px screen.
  .org 0x0885D618
    li s3,480-BOARD_NAME_WIDTH-32
    li s2,480-BOARD_NAME_WIDTH
  .endorg
  .org 0x0885d640
    li s3,BOARD_NAME_WIDTH
  .endorg

  .org 0x0885D68C
    li a1,BOARD_NAME_WIDTH
  .endorg

  ; Character-count centering assumes Japanese fixed-width glyphs. Align
  ; both VWF strips inside their blue rectangles with the same 4px inset.
  .org 0x0885D7E0
    li s3,480-BOARD_NAME_WIDTH+BOARD_NAME_PADDING+1 ; Leaf subtracts one.
    nop
    nop
    nop
    nop
    nop
    nop
  .endorg
  .org 0x0885d880
    li a0,BOARD_NAME_PADDING+1
  .endorg
  ; Render the bounded name strip rather than one 14px tile per character.
  ; The parser's character count remains unchanged for script advancement.
  .org 0x0885D800
    li s1,BOARD_NAME_TILES
  .endorg
  .org 0x0885D858
    li s1,BOARD_NAME_TILES
  .endorg

  ;Parameter to render nameplate only up n characters, previously 7
  .org 0x0885c46c
    li	a2,0x20;	li	a2,0x7
  .endorg

  ;VWF intercept for board game name plate, this is also used in a few other
  ;places like the menu rendering
  ;Allow register used in counting index for offset calc to be repurposed
  .org 0x0888621C
    nop;  	addiu	s1,s1,0x1
  .endorg
  .org 0x08886204
    jal vwf_eboot_menu ;	addu	a2,a2,a1
  .endorg

  .org 0x08886214
    jal draw_font_grid_glyph
  .endorg

  ; Center the 120px title band inside the native 122px blue card frame.
  .org 0x0885B108
    li a0,87
  .endorg
  .org 0x08858C30
    li a0,87
  .endorg

  ; Board-space information uses measured heading offsets and full wrapping.
  .org 0x0884241C
    jal board_panel_header_offsets
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
  .endorg
  .org 0x08842468
    move t0,v1
  .endorg
  .org 0x0884247C
    jal queue_board_panel_description-0x08804000
  .endorg
  ; Extra locals hold a single screen-clamped layout for frame/text/pointer.
  .org 0x08842868
    addiu sp,sp,-0x30
  .endorg
  .org 0x08842A3C
    addiu sp,sp,0x30
  .endorg
  .org 0x0884298C
    jal layout_equipment_popup_frame
    nop
  .endorg
  .org 0x0884299C
    nop
  .endorg
  .org 0x088429B8
    jal equipment_popup_pointer
    nop
  .endorg
  .org 0x08842A18
    jal draw_board_panel_text-0x08804000
  .endorg

  ; Five full-size effect rows end at Y150, inside the enlarged panel.
  .org 0x0885888C
    li t0,100
  .endorg
  .org 0x0885AFA8
    li t0,100
  .endorg

  .org 0x088780C8
    ;This area of code iterates over the text texture, creating verts for the
    ;GE display list, inexiplacbly it increments the x by 2 less than u value
    ;when creating the xyzuv list, this is fine if the characters are more
    ;spaced out but the VWF font causes it to break
    nop ;	addiu	a0,a0,-0x2
  .endorg

  .org 0x08871030
    ;Rendering function for Album names in the extra menu
    ;Another text texture iteration bug
    ;Increments u coord by 0x12, increments x by 0x10
    ;Fixed by increasing the x coord inc to 12
    addiu	a0,s2,0x12; 	addiu	a0,s2,0x10
  .endorg

  ;Same thing on the scene selection menu in the extra menu
  .org 0x088739cc
    addiu	a0,s2,0x12;	addiu	a0,s2,0x10
  .endorg

  .org 0x08885F6C
    ;Overwrite max strlen from function call with 255
    li s2,0xFF; 	andi	s2,a3,0xFFFF
  .endorg

  ;Original code
  ; .org 0x885C848
  ;0x885C848	lhu	s0,0x0(a2)   ;Load cur char
  ;0x885C84C	lbu	a0,0xE(s1)   ;Load line number
  ;0x885C850	lbu	a1,0xD(s1)   ;Load char position
  ;0x885C854	sll	a0,a0,0x8    ;Shift line number into char buffer offset
  ;0x885C858	addu	a0,a0,a1 ;Combine offset with line positon
  ;0x885C85C	sll	a1,a0,0x4    ; charPosition * 16 merged, copied to a1
  ;0x885C860	subu	a1,a1,a0 ;convert to vram address?
  ;8E260048   	lw	a2,0x48(s1)  ;Load texture VRAM address
  ;0885C868		subu	a0,a1,a0 ;
  ;0885C86C		lui	t0,0x894
                                 ;On Line 1
  ;0x0885C870	sra	a0,a0,0x1    ;Values in a0: 700, 707, 70E, 715
                                 ;On Line 2
                                 ; E00, E07, E0E

  ;0x0885C874	addiu	t0,t0,-0x46F8
  ;0x0885C874	addu	a2,a2,a0
  ;0x0885C87C	lw	t3,0x8(t0)
  ;0x0885C880	move	a0,s0
  ;0x0885C884	move	a1,v0
  ;0x0885C888	li	a3,0x2
  ;0x0885C88C	li	t0,0x100
  ;0x0885C890	li	t1,0xE
  ;0x0885C894	jalr	t3

  .org 0x885C848
    nop
    nop
    nop
    nop
    jal vwf_boardgame
    nop
    nop
    nop
    nop
    lui	t0,0x13
    nop
  .endorg

  ;Replace free play stage select description rendering
  ;.org 0x0887D138 ; This appears to copy the pointer to a buffer used
                   ; used later, so instead hook on the text rendering using
                   ; the pointer
    ;nop  ; 	jal	z_un_08877f50
  ;.endorg

  ;

  .org 0x0887D15C
    nop  ; 	jal	z_un_08877f50
  .endorg

  .org 0x08886160
    ;a0 contains 0978581C, pointer to copy of string
    j mapSelectMethod
    @postMapSelect:
    ;nop ; 	li	s1,0x0
  .endorg

  ;Function call for rendering menu entries
  ; a3 is the space between segments
  ;	jal	z_un_08877f50, this adds to the display list entries
  .org 0x0887D11C
    li	a0,16+1; Replace starting X Coord with 16 (left edge of text area)
  .endorg

  ; Center the full-size heading and size the native panel to clear its rim.
  .org 0x0887B55C :: li a1,SETUP_PARAMETER_FRAME_MIDDLE
  .org 0x0887B564 :: li a3,SETUP_PARAMETER_FRAME_X
  .org 0x0887B624 :: li a0,SETUP_PARAMETER_HEADING_X
  .org 0x0887B648 :: li t3,1 ; Exactly the prepared heading's single row.
  .org 0x0887D120
    li	a1,141; Height of text box
  .endorg
  .org 0x0887D13C
    li t3,0xFF; Flag for rendering more than just one line
  .endorg
  ;This appears to be some kind of safeguard for strlen, not a thing anymore,
  ;Just hardcode a reasonably big number
  .org 0x08877FFC
    li	a0,20
  .endorg
  ;0x09785800 is an array of values for the text display denoting the cutoff for
  ;For each line, anyway, hardcoded now
  .org 0x088780D0
    li a0,20
  .endorg
  ;Second place this value is retrieved
  .org 0x08878094
    li a0,20
  .endorg

  ; Original single profile band: compact English heading plus full value.
  .org 0x088793A4
    addiu a0,s4,71 ; Grid draws at X-1: heading ends X+68, gap 2px.
  .endorg
  .org 0x08879334
    li a2,150
  .endorg
  .org 0x0887939C
    li a1,151
  .endorg
  .org 0x08939D18 + 152*8
    .dh 68,16,68,16
  .endorg
  .org 0x0893A214 + 152*4
    .dh 64,448
  .endorg

  ; Score comparison uses the conventional p suffix on both values. Patch
  ; the constant, retaining the native store (the old patch overwrote it).
  .org 0x0883FD90
    li fp,0x0C5
  .endorg
  .org 0x0883FE90
    sh fp,0(a0)
  .endorg

  ; Full Points caption, preserving the original result panel and digit size.
  .org 0x08840A64
    addiu a0,s1,20
  .endorg
  .org 0x08840B04
    addiu a0,s1,134
  .endorg
  .org 0x08938A00 + 149*8
    .dh 44,16,44,20
  .endorg
  .org 0x089396A8 + 149*4
    .dh 448,336
  .endorg

  ; Movement count precedes its complete singular/plural English unit.
  ; Shared button hints use the same caption font; preserve the old cell's
  ; separately sampled fragment by isolating View Map in unused atlas space.
  .org 0x089396A8 + 82*4
    .dh 88,336
  .endorg
  ; Shared board Back prompt: full wording in its original atlas position.
  ; Four empty pixels to the right accommodate the same 10px hint font.
  .org 0x08938A00 + 24*8
    .dh 24,10,24,10
  .endorg
  .org 0x0883DC64
    nop
  .endorg
  .org 0x0883DC88
    li a1,72
  .org 0x0883DCAC
    li a1,44
  .org 0x0883DCB8
    jal draw_move_unit-0x08804000
  .org 0x0883DCD4
    li a2,6
  .endorg
  .org 0x08938A00 + 262*8
    .dh 64,20,64,20
    .dh 72,20,72,20
  .org 0x089396A8 + 262*4
    .dh 256,320
    .dh 360,0
  .endorg

  ; Full checkpoint labels are connected to the actual projected star.
  .org 0x0883CF68
    jal checkpoint_label_uv
    nop
  .org 0x0883CF74
    nop
  .org 0x0883CF7C
    nop
    nop
    nop
  .endorg
  .org 0x0883CF94
    jal layout_checkpoint_anchor
    nop
    nop
    nop
  .endorg
  .org 0x0883CFB0
    jal draw_checkpoint_anchor-0x08804000 ; Existing PRX R_MIPS_26 relocation.
  .endorg
  .org 0x08938A00 + 331*8
    .dh 128,42,128,42
  .endorg
  ; Two 32KiB 4bpp chunks; retain the original 64KiB RAM texture slot.
  .org 0x0883AFAC
    li a2,0x8000 ; Match the expanded-size stride used by the chunk decoder.
  .endorg
  .org 0x08959AE0
    .word 0x10000,0x8000,0x00800200
  .endorg
  .org 0x08959AF0
    .dh 512,256
  .endorg
  .org 0x08959AFC
    .dh 512,256
  .endorg

  .org 0x08865B18
    sll a1,v0,5
    nop
    nop
    lui a0,0x0150
    addiu a0,a0,0x0140
  .endorg

  ; Right-align status badges to the original X+68 endpoint. Read each
  ; native sprite's actual draw width; numeric GP and panel art stay intact.
  ; Three native 8px GP digits need six pixels of the unused icon gap.
  ; One/two-digit totals retain X+18; three-digit totals start at X+12,
  ; ending at X+36 with a one-pixel gap before the widest badge at X+37.
  .org 0x08865A7C
    addiu a3,s1,56
    ori a0,zero,8
    move a1,v0
    addiu a2,s5,-6
    sltiu t1,v0,100
    movn a2,s5,t1
    move t0,s0
    move t1,zero
  .endorg
  .org 0x08865B7C :: addiu a1,s2,68
  .org 0x08865B80
    addiu a2,s1,54
    addiu a0,s3,154
    sll v0,a0,3
    lui v1,0x0894
    addu v0,v0,v1
    lhu v0,-0x75FC(v0) ; 0x08938A00 + sprite*8 + draw-width
    subu a1,a1,v0
  .endorg
  .org 0x08938A00 + 162*8 :: .dh 31,12,31,12
  .org 0x08938A00 + 163*8 :: .dh 31,12,31,12
  .org 0x089396A8 + 162*4 :: .dh 320,322
  .org 0x089396A8 + 163*4 :: .dh 352,322
  .org 0x089396A8 + 165*4 :: .dh 384,322

  .org 0x08938A00 + 182*8
    .dh 28,14,28,14
  .endorg

  .org 0x089396A8 + 182*4
    .dh 320,336
  .endorg

  ; Full English system-menu labels; preserve action IDs and center positions.
  .org 0x08936530 + 4*8
    .dh 108,16,108,16
    .dh 108,16,108,16
  .endorg
  .org 0x08936828 + 5*4
    .dh 404,0
  .endorg
  .org 0x08947A28 + 0x1C + 4*8 + 2
    .dh 9
  .endorg
  .org 0x08947A28 + 0x5C + 0x1C + 4*8 + 2
    .dh 9
  .endorg
  .org 0x088897B0
    li a0,0xFFFF ; No appended Japanese suffix; full label is in sprite 4/5.
  .endorg

  ; Prologue question occupies the original two adjacent source cells.
  .org 0x08936590 + 70*8
    .dh 228,16,228,16
  .endorg
  .org 0x08947AE0 + 39*0x28 + 0x18
    .dh 70,83,83,83,83,83,83,83
  .endorg

  ; Storage warning is drawn in full by its dedicated effect callback.
  .org 0x08947AE0 + 6*0x28 + 0x18
    .dh 83,83,83,83,83,83,83,83
  .endorg
  .org 0x08947AE0 + 7*0x28 + 0x18
    .dh 83,83,83,83,83,83,83,83
  .endorg
  .org 0x08947AE0 + 11*0x28 + 0x18
    .dh 83,83,83,83,83,83,83,83
  .endorg
  .org 0x0895B9BC + 2*4
    .word draw_storage_warning-0x08804000
  .endorg

  ; Backlog calls retain their existing JAL relocations, hence relative targets.
  .org 0x088080D8
      jal draw_backlog_label-0x08804000
  .org 0x088080FC
      jal draw_backlog_body-0x08804000
  .org 0x0880800C
      jal position_backlog_voice_icon
       nop

  ; Native persistent read flags alias continuation IDs to source messages.
  ; Leave each relocated LUI in the jump delay slot intact.
  .org 0x0881A4DC
      j read_story_message_flag
  .org 0x0881A564
      j write_story_message_flag

  ; Isolate START from the neighboring Free Play descender in the title atlas.
  .org 0x08936D50
      .dh 204,128
  .endorg

  ; Correct inherited New Game / Continue artwork mapped to opposite actions.
  .org 0x08936D50 + 4*4
    .dh 284,0
    .dh 284,16
  .endorg
  .org 0x08936D50 + 10*4
    .dh 376,0
    .dh 376,16
  .endorg

  ; Complete English return confirmations in their own source cells.
  ; Save play results: a complete question replaces the five Japanese pieces.
  ; All 50 native dialogs use the complete caption catalog, including callback text.
  .org 0x08888414 :: j modal_draw
    nop
  .endorg
  .org 0x08947AE0 + 25*0x28 + 0x18
    .dh 83,83,83,83,83,83,83,83
  .endorg
  ; Generic selection prompt: one complete English question, not three fragments.
  .org 0x08936590 + 9*8
    .dh 90,16,90,16
  .endorg
  .org 0x08936858 + 9*4
    .dh 422,192
  .endorg
  .org 0x08947AE0 + 5*0x28 + 0x18
    .dh 9,83,83,83,83,83,83,83
  .endorg
  .org 0x08947AE0 + 5*0x28 + 0x14
    .dh 37 ; Center the 90px English line in the original 188px prompt.
  .endorg

  .org 0x08936590
    .dh 124,16,124,16
    .dh 84,16,124,16
    .dh 124,16,124,16
  .endorg
  .org 0x08936858
    .dh 296,32
    .dh 428,32
    .dh 296,32
  .endorg
  .org 0x08947AE0 + 0*0x28 + 0x14
    .dh 38,11
    .dh 2,83,83,83,83,83,83,83
  .endorg
  .org 0x08947AE0 + 1*0x28 + 0x14
    .dh 18,1
    .dh 2,83,83,83,83,83,83,83
  .endorg
  .org 0x08947AE0 + 2*0x28 + 0x14
    .dh 18,1
    .dh 1,83,83,83,83,83,83,83
  .endorg
  .org 0x08947AE0 + 26*0x28 + 0x14
    .dh 38,11
    .dh 2,83,83,83,83,83,83,83
  .endorg

  ;Patch eboot strings, pointers are overwriten in eboot.bin
  .relativeinclude on
  .include "ebootstringsPTR.asm"
  .include "options_layout.inc"
  .include "board_choice_layout.inc"
  .include "equipment_popup_layout.inc"
  .include "modal_dialog_layout.inc"
  .include "sale_layout.inc"
  .relativeinclude off
.close


;define those strings in pr.bin as it appears to be always loaded

; The native high-address allocator moves PR down by the 64 KiB extension.
; lt.bin is allocated first and retains its original address 0x099AA000.
.open "0_original\\DATA\\pr.bin","3_patched\\DATA\\pr.bin",0x098F4000
  ;  Free spots
  ;  0x70860 to 0x81FDF
  ;  0x95F60 to 0xA13EF

  .org 0x098F4000 + 0x70860
  .region 0x81FDF - 0x70860
  .endregion

  .org 0x098F4000 + 0x95F60
  .region 0xA13EF - 0x95F60
  .endregion

  .relativeinclude on
  .include "ebootstringsDEF.asm"
  .include "card_titles.inc"
  .include "story_pagination.inc"
  .include "backlog_layout.inc"
  .include "board_labels.inc"
  .include "board_panel_layout.inc"
  .include "resident_ui_data.inc"
  .include "resident_ui.inc"

  .autoregion
    ;Import obj doesn't use the relative include directive, it operates
    ;from the assemblers working directory when called
    .importobj ".\tools\src\eboot\test.o"
  .endautoregion
  .include "checkpoint_panels.inc"
  .include "subject_notice.inc"
  .include "battle_names.inc"
  .include "lap_banner.inc"
  .include "map_legend.inc"
  .include "selection_names.inc"
  .include "copyright_outline.inc"
  .include "checkpoint_anchor.inc"
  .include "player_count.inc"
  .include "selection_name_lines.inc"
  .include "equipment_popup.inc"
  .include "ranking_names.inc"
  .include "save_results.inc"
  .include "save_results_pixels.inc"
  ; New subtitle data/code uses only this separately allocated extension.
  ; Prior helpers keep file offsets and relink to the native allocated base.
  .org 0x098F4000+0xA5800
  .area 0x10000-16,0
  .include "voice_subtitles.inc"
  .include "modal_ui.inc"
  .include "viewer_labels.inc"
  .include "sale_ui.inc"
  .endarea
  .org 0x098F4000+0xB5800-16
  .fill 16,0 ; Recomputed after resident font and UI insertion.


   .relativeinclude off
.close
