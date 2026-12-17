s32 extras_reduce_index_by_step(s32 a,s32 b,s32 c){s8 x=a,y=b;u8 z=c;if(y>0){while(x>=z)x-=y;}else if(y<0){while(x<0)x+=y;}return (u8)x;}typedef struct {u8 p[0x174];u8 flag;u8 q[11];s16 value;u8 r[0x4A];s16 timer;} GameState39;
extern GameState39 extras_menu_state;
extern s32 audio_channel_get_current_id(s32);extern void extras_track_build_unlocks(void);
void extras_init_track_menu(void){extras_menu_state.flag=0;extras_menu_state.value=audio_channel_get_current_id(0);extras_menu_state.timer=10;extras_track_build_unlocks();}