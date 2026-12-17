typedef struct {s32 a;u8 pad4[4];u8 state;u8 pad9[3];s32 handle;u8 pad10[0x7c];s32 value,zero;} State329;
extern State329 movie_playback_state;
extern s32 movie_get_paused(s32);
extern void movie_set_paused(s32,s32);
void movie_set_record_table(s32 a,s32 b){movie_playback_state.value=a;movie_playback_state.zero=0;movie_playback_state.state=255;movie_playback_state.a=b;}
s32 movie_current_is_paused(void){s32 r=0;if(movie_playback_state.state==1)r=movie_get_paused(movie_playback_state.handle)&255;return r;}
void movie_set_current_paused(s32 a){if(movie_playback_state.state==1){if(a==1&&movie_get_paused(movie_playback_state.handle)==0){movie_set_paused(movie_playback_state.handle,1);goto end;}if(a==0&&movie_get_paused(movie_playback_state.handle)!=0)movie_set_paused(movie_playback_state.handle,0);}end:;}
s32 approach_float_eighth(f32*p,f32 target,f32 step){f32 old=*p;f32 delta=(target-old)*0.125f;if((!(step<=0.0f)&&delta<step)||((step<0.0f)&&!(delta<=step)))delta=step;*p=delta+old;if((!(step<=0.0f)&&!(*p<target))||((step<0.0f)&&*p<=target)){*p=target;return 1;}return 0;}