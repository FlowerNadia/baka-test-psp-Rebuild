extern int gzip_parse_header(int,int,int*,int*,int,int);
int gzip_get_original_name(int a){int v;return gzip_parse_header(a,0,&v,0,0,0)<0?0:v;}
s32 extras_reduce_index_by_step(s8 a,s8 b,u8 c){if(b>0){while(a>=c)a-=b;}else if(b<0){while(a<0)a+=b;}return (u8)a;}
extern u8 extras_menu_state[];
extern s32 input_map_poll(void*,s32);
extern void extras_return_to_carousel(void);
void extras_blc_input_tick(void){if(!extras_menu_state[0x41C]){s32 v=input_map_poll(extras_menu_state+0x56C,0);if(v< -1 && v>= -2)extras_return_to_carousel();}}
extern s32 audio_channel_get_current_id(s32);
extern void extras_track_build_unlocks(void);
void extras_init_track_menu(void){u8*p=extras_menu_state;p[0x174]=0;*(s16*)(p+0x180)=audio_channel_get_current_id(0);*(s16*)(p+0x1CC)=10;extras_track_build_unlocks();}