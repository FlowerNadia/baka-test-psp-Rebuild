typedef struct {u8 p[4];u8 state;u8 p5[11];s32 value;} State6;
typedef struct {s32 (*f[16])();} Table6;
typedef struct {s32 (*f[19])();} Other6;
extern State6 media_playback_state;
extern Table6 fade_api;
extern Other6 media_playback_api;
s32 media_playback_step_fade(void){
 switch(media_playback_state.state){
 case 1:fade_api.f[7]();fade_api.f[8](256);media_playback_state.value=-255;return 1;
 case 2:fade_api.f[10]();fade_api.f[11](256);media_playback_state.value=255;return 1;
 case 3:
 if(fade_api.f[3]()==255){fade_api.f[10]();fade_api.f[11](256);media_playback_state.value=255;}
 else if(fade_api.f[3]()==-255){fade_api.f[7]();fade_api.f[8](256);media_playback_state.value=-255;}
 else media_playback_state.value=0;
 return 1;
 case 4:media_playback_state.value=-255;return 1;
 case 5:media_playback_state.value=255;return 1;
 case 6:
 if(media_playback_api.f[12]() && fade_api.f[8](8)){media_playback_state.value=0;media_playback_api.f[6](0);return 1;}break;
 case 7:media_playback_state.value=0;fade_api.f[4](0);break;
 default:media_playback_state.value=0;return 1;
 }
 return 0;
}