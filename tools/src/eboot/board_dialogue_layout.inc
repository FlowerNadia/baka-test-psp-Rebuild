; Native board speech uses 14px glyph tiles in two 256px texture strips.
; Keep a 196px body viewport and the existing two-row bubble artwork.
BOARD_BODY_WIDTH equ 196
BOARD_BODY_ROWS equ 2
BOARD_BODY_TILES equ 14
BOARD_TEXTURE_WIDTH equ 256
BOARD_LINE_HEIGHT equ 14
BOARD_LINE_STRIDE equ 0x700
BOARD_BUBBLE_MIDDLE_WIDTH equ 178
BOARD_TOP_MIDDLE_X equ 192
BOARD_BOTTOM_MIDDLE_X equ 174
; Full speaker names use the same padded blue band on both sides.
BOARD_NAME_WIDTH equ 152
BOARD_NAME_PADDING equ 4
BOARD_NAME_TILES equ 11
