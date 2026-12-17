extern u8 system_save_live[];
typedef struct {u32 p[6];void (*end)(void);void (*begin)(void);} TFD68;
typedef struct {u32 p[8];s32 (*two)(s32);s32 (*one)(s32);u32 q;s32 (*four)(s32);s32 (*three)(s32);} QFD68;
extern TFD68 scene_api;extern QFD68 fade_api;
void event_hook_dispatch(s32,s32);void audio_play_channel0(s32);s32 audio_channel_get_current_id(s32);s32 audio_channel_is_fading(s32);
s32 audio_channel0_transition_step(s32 a,s32 b,s32 c,s32 d) {
 s32 id=a&65535;
 s32 mode=b&255;
 s32 value=c&65535;
 s32 flag=d&255;
 d=0;
 if(flag>=11) flag=system_save_live[0x15f4];
 if(mode>=5) return 1;
 scene_api.begin();
 if(flag==0) {
  if((u64)(u32)mode==1ULL) {if(fade_api.one(value)) d=1;}
  else if(mode==2) {if(fade_api.two(value)) d=2;}
  else if(mode==3) {if(fade_api.three(value)) d=3;}
  else if(mode==4) {if(fade_api.four(value)) d=4;}
  if(d==mode) {
   scene_api.end();event_hook_dispatch(4,id);return 1;
  }
 } else {
  if(id==audio_channel_get_current_id(0)) {
   if((u64)(u32)mode==1ULL) {d=audio_channel_is_fading(0)==0;value=(d+fade_api.one(value))&65535;value=value<2;}
   else if(mode==2) {value=(fade_api.two(value)+1)&65535;value=value<2;}
   else if(mode==3) {d=audio_channel_is_fading(0)==0;value=(d+fade_api.three(value))&65535;value=value<2;}
   else if(mode==4) {value=(fade_api.four(value)+1)&65535;value=value<2;}
   else {value=((audio_channel_is_fading(0)==0)+1)&65535;value=value<2;}
   if(!value) {scene_api.end();return 1;}
  } else {audio_play_channel0(id);event_hook_dispatch(4,id);}
 }
 return 0;
}
