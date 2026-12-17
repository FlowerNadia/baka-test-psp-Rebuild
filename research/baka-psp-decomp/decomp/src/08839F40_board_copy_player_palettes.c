extern u8 board_player_table[];
extern s32 board_scene_state[];
extern u8 *items_get_or_default(void *, u8);
extern s32 board_character_pack_offset(u16);
extern void libc_copy_bytes(s32,s32,s32);
void board_copy_player_palettes(u8 a,u8 b) {
u8 x; s32 d,p; u16 id;
x=items_get_or_default(board_player_table,a)[9];
id=x+2; d=board_scene_state[0]; p=board_scene_state[1]; libc_copy_bytes(d,p+board_character_pack_offset(id),0x400);
id=x+11; d=board_scene_state[0]+0x800; p=board_scene_state[1]; libc_copy_bytes(d,p+board_character_pack_offset(id),0x400);
x=items_get_or_default(board_player_table,b)[9];
d=board_scene_state[0]+0x400; id=x+2; p=board_scene_state[1]; libc_copy_bytes(d,p+board_character_pack_offset(id),0x400);
d=board_scene_state[0]+0xC00; p=board_scene_state[1]; libc_copy_bytes(d,p+board_character_pack_offset((u16)(x+11)),0x400);
d=board_scene_state[0]+0x1000;p=board_scene_state[1];
libc_copy_bytes(d,p+board_character_pack_offset(1),0x400);
d=board_scene_state[0]+0x1400;p=board_scene_state[1];
libc_copy_bytes(d,p+board_character_pack_offset(0),0x400);
}