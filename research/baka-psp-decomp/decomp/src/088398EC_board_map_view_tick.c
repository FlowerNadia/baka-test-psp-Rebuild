extern u8 board_scene_state[];
extern s32 (*D_0893C00C[])(void*,s32,s32);
void board_reset_tile_picker(void*);
s32 board_tile_picker_step(void*,s32,s32);
s32 board_map_view_tick(u8 arg0) {
switch ((s32)board_scene_state[0x18]) {
case 0: board_reset_tile_picker(board_scene_state+0x114);board_scene_state[0x18]++;break;
case 1: if(D_0893C00C[19](board_scene_state+0x16,16,0)){board_scene_state[0x22]=2;board_scene_state[0x18]++;}break;
case 2: if(board_tile_picker_step(board_scene_state+0x114,0,0))board_scene_state[0x18]++;break;
case 3: if(!arg0)board_scene_state[0x18]++;else if(D_0893C00C[18](board_scene_state+0x16,16,255))board_scene_state[0x18]++;break;
default:board_reset_tile_picker(board_scene_state+0x114);board_scene_state[0x22]=0;board_scene_state[0x18]=0;return 2;
}return 0;
}