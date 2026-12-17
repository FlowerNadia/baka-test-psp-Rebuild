typedef struct {u8 pad[10];u8 id;u8 padB[6];u8 state;} S6;
typedef struct {u8 pad[0x7c];s32 handle;u8 pad80[0x28];u8 task[0x98];} G6;
extern G6 board_scene_state;
extern s32 board_info_panel_step_alpha(s32,s32),board_tile_pixel_x(u8),board_tile_pixel_y(u8),board_motion_step(void*),board_event_overlay_tick(void);
extern void board_camera_pan_to(s32,s32,s16),sound_play_rotating_effect(s32),board_event_overlay_begin(s32,s32,s32);
s32 card_use_tile_effect_tick(S6*p){
 s32 x;
 switch(p->state){
 case 0:
 if(board_info_panel_step_alpha(board_scene_state.handle,0)){
 x=board_tile_pixel_x(p->id);
 board_camera_pan_to(30,x,(s16)(board_tile_pixel_y(p->id)-100));
 p->state++;
 }break;
 case 1:
 if(board_motion_step(board_scene_state.task)){
 sound_play_rotating_effect(29);board_event_overlay_begin(7,0,0);p->state++;
 }break;
 case 2:
 if(board_event_overlay_tick())p->state++;
 break;
 default:p->state=0;return 1;
 }
 return 0;
}