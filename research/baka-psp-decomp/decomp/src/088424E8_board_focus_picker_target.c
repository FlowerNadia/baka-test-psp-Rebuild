extern u8 board_scene_state[];
extern void *memset(void*,s32,u32);
void board_reset_wheel(void){memset(board_scene_state+0xcc,0,0x48);}
extern void board_tile_id(u8),board_tile_group(u8),board_tile_info_set_index(void*,u8),board_build_tile_info(void*);
void board_build_tile_popup(void *p,u8 n){void *q=(u8*)p+8;board_tile_id(n);board_tile_group(n);board_tile_info_set_index(q,n);board_build_tile_info(p);}
typedef struct {u8 pad[0x14];f32 x,y;u8 tail[12];} Position40;
extern void board_player_reset(Position40*),board_player_relocate(Position40*,u8),board_camera_pan_to(s32,s16,s16);
void board_focus_picker_target(void *p,u8 n){Position40 a;if(n!=255){((u8*)p)[7]=n;board_player_reset(&a);board_player_relocate(&a,n);board_camera_pan_to(30,(s16)(s32)a.x,(s16)(s32)a.y);}}
void board_reset_tile_picker(void *p){memset(p,0,20);((u8*)p)[7]=255;((u8*)p)[14]=7;}