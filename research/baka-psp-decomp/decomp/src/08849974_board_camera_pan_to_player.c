typedef struct {char pad[0x40];f32 scale;char rest[0xFC];} SceneState;
extern SceneState board_scene_state;
extern void board_motion_get_draw_origin(void*),board_motion_set_pixel_xy(void*,s16,s16),board_motion_set_target(void*,s32,s16,s16),board_motion_compute_velocity(void*);
void board_camera_get_draw_origin(void){board_motion_get_draw_origin((char*)&board_scene_state+0xA8);}
void board_camera_set_position(s16 a,s16 b){board_motion_set_pixel_xy((char*)&board_scene_state+0xA8,a,b);}
void __attribute__((noinline)) board_camera_pan_to(s32 unused,s16 a,s16 b){void*p=(char*)&board_scene_state+0xA8;board_motion_set_target(p,30,(s16)(a-176),(s16)(b-6));board_motion_compute_velocity(p);}
void board_camera_pan_to_player(void*a){s16 x=(s32)*(f32*)((char*)a+0x14);s16 y=(s32)*(f32*)((char*)a+0x18);f32 scale=board_scene_state.scale;board_camera_pan_to(30,(s16)(s32)(x*scale),(s16)(s32)(y*scale));}