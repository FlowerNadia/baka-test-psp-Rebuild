extern u8 board_anim4_overlay_state[4],board_event_overlay_state[8];
extern void (*scene_api[])(void);
void audio_stop_channel(s32); void group7_anim_configure(s32,s32,s32,s32); s32 group7_anim_load_step(void); void group7_anim_release(void); s32 group7_anim_advance_or_skip(s32); void board_anim4_overlay_reset(void*);
s32 board_anim4_overlay_tick(void) {
s32 state=board_anim4_overlay_state[0]; switch(state) {
case 0:
board_event_overlay_state[1]=1; board_anim4_overlay_state[1]=1;
group7_anim_configure(4,0x2000,0,0); scene_api[9](); board_anim4_overlay_state[0]=1; break;
case 1: if(group7_anim_load_step()) board_anim4_overlay_state[0]=2; break;
case 2: if(group7_anim_advance_or_skip(0)) {state=3;audio_stop_channel(3);group7_anim_release();group7_anim_configure(0,0,0,0);scene_api[8]();board_anim4_overlay_state[0]=state;} break;
default:board_event_overlay_state[1]=0;board_anim4_overlay_reset(board_event_overlay_state);return 1;
} return 0;}