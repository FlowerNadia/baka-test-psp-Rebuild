extern s32 board_ui_pack_offsets[20];
s32 board_ui_pack_get_offset(u16 a) {
switch(a < 20) {case 0: return 0; default:return board_ui_pack_offsets[a];}
}