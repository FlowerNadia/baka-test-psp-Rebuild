#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern s32 (*pad_api[])(s32);
extern s32 audio_channel_is_idle(s32);extern void voice_stop_dialogue(void);
s32 board_finish_voice_if_ready(void){s32 a,b;a=pad_api[4](0);b=pad_api[5](0);if(audio_channel_is_idle(2)){voice_stop_dialogue();return 1;}else if(a&0x2000){voice_stop_dialogue();return 1;}else if(b&0x200){voice_stop_dialogue();return 1;}return 0;}
extern s32 board_player_table,board_scene_state;
extern s32 board_two_string_dialog_tick(u8,u8,u8,u16,u16);extern s32 items_get_or_default(void*,s32);extern void board_player_set_cpu_control(s32,s32);
s32 board_cpu_delegation_prompt(u8 a){s32 r=board_two_string_dialog_tick(1,1,2,46,45);if(r){board_player_set_cpu_control(items_get_or_default(&board_player_table,a),0);if(r==1){board_player_set_cpu_control(items_get_or_default(&board_player_table,a),1);F(&board_scene_state,u8,0x28)=1;}}return r;}
extern s32 board_move_action_tick(void),card_use_tick(s32),board_map_view_tick(s32),board_options_poll(s32);
s32 board_turn_action_tick(void){u8 kind=F(&board_scene_state,u8,0x29);if(kind<5U){switch(kind){default:return board_move_action_tick();case 1:return card_use_tick(F(&board_scene_state,s32,0x12c));case 2:return board_map_view_tick(1);case 3:return board_cpu_delegation_prompt(F(&board_scene_state,u8,0x46));case 4:F(&board_scene_state,u8,0x27)=1;return board_options_poll(1);}}return 0;}
typedef struct {f32 x,y,z;} Vec3;typedef struct {u32 x,y,z;} Raw3;
extern void board_get_tile_pixel_position(u8,s16*,s16*);
void board_player_movement_delta(Vec3*out,u8*p){Vec3 v;s16 x,y,x2,y2;board_get_tile_pixel_position(p[5],&x,&y);board_get_tile_pixel_position(p[6],&x2,&y2);{s32 dx=x-x2,dy=y-y2;v.x=dx;v.y=dy;v.z=0.f;}v.x/=20.f;v.y/=20.f;v.z/=20.f;*(Raw3*)out=*(Raw3*)&v;}