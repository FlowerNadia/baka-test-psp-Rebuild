typedef struct {u8 state,active,pad[2],mode,pad5;s16 timer;f32 y;} State;
typedef struct {u8 pad[24];f32 y;u8 gap[8];s16 alpha;} Obj;
extern State board_warp_overlay_state;extern u8 board_event_overlay_state[8],board_player_table[208];
extern void (*scene_api[22])(void);
extern s32 board_get_focus_player(void);extern Obj *items_get_or_default(void*,s32);
extern void group7_anim_configure(s32,s32,s32,s32);extern void sound_play_rotating_effect(s32);extern void board_player_set_visual_state(Obj*,s32);
extern s32 group7_anim_load_step(void);extern s32 board_player_fade_out(Obj*,s32);extern s32 board_player_fade_in(Obj*,s32);
extern s32 group7_anim_advance_or_skip(s32);extern void audio_stop_channel(s32);extern void group7_anim_release(void);extern void board_warp_overlay_reset(u8);
s32 board_warp_overlay_tick(void){
s32 limit=0;u8 done=0;Obj *obj; s32 id=board_get_focus_player();obj=items_get_or_default(board_player_table,id);
s32 state=board_warp_overlay_state.state;switch(state){
case 0:
board_event_overlay_state[1]=1;board_warp_overlay_state.active=1;
group7_anim_configure(board_warp_overlay_state.mode&65535,0,0,0);
if(board_warp_overlay_state.mode==0)board_warp_overlay_state.y=obj->y;
else if(board_warp_overlay_state.mode==1)board_warp_overlay_state.y=obj->y-130.0f;
sound_play_rotating_effect(35);scene_api[9]();board_player_set_visual_state(obj,0);board_warp_overlay_state.state=1;break;
case 1:if(group7_anim_load_step())board_warp_overlay_state.state=2;break;
case 2:
if(board_warp_overlay_state.mode==0)limit=26;else if(board_warp_overlay_state.mode==1)limit=20;
if(++board_warp_overlay_state.timer>=limit){
board_warp_overlay_state.timer=(u8)limit;done=1;
if(board_warp_overlay_state.mode==0){if(board_player_fade_out(obj,12))done=2;}
else if(board_warp_overlay_state.mode==1){if(board_player_fade_in(obj,12))done=2;}}
if(board_warp_overlay_state.mode==0)obj->y=board_warp_overlay_state.y-(130.0f-((f32)obj->alpha/255.0f)*130.0f);
else if(board_warp_overlay_state.mode==1)obj->y=board_warp_overlay_state.y+((f32)obj->alpha/255.0f)*130.0f;
if(group7_anim_advance_or_skip(0))done++;
if(done>=2){state=3;audio_stop_channel(3);group7_anim_release();scene_api[8]();board_warp_overlay_state.state=state;}break;
default:board_event_overlay_state[1]=0;board_warp_overlay_reset(board_warp_overlay_state.mode);return 1;
}return 0;}