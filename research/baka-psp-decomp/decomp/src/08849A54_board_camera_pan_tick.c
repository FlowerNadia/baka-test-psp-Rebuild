/* identical to board_camera_get_draw_origin (matched), with its names changed by decompdecomp */
extern char board_scene_state[];
extern void board_motion_step(void*),board_motion_set_pixel_xy(void*,s16,s16),board_motion_set_target(void*,s32,s16,s16),board_motion_compute_velocity(void*);
void board_camera_pan_tick(void){board_motion_step(board_scene_state+0xA8);}
void board_camera_set_position(s16 a,s16 b){board_motion_set_pixel_xy(board_scene_state+0xA8,a,b);}
void __attribute__((noinline)) board_camera_pan_to(s32 unused,s16 a,s16 b){void*p=board_scene_state+0xA8;board_motion_set_target(p,30,(s16)(a-176),(s16)(b-6));board_motion_compute_velocity(p);}
void board_camera_pan_to_player(void*a){s16 x=(s32)*(f32*)((char*)a+0x14);s16 y=(s32)*(f32*)((char*)a+0x18);f32 scale=*(f32*)(board_scene_state+0x40);board_camera_pan_to(30,(s16)(s32)(x*scale),(s16)(s32)(y*scale));}