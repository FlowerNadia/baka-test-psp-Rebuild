typedef struct {u8 busy,state;u16 kind;u8 p4,sub,ready,p7;u16 timer,pA;u32 mask;s32 handle,arg;u8 pad[4];s32 arg2;u16 opt,done;} S2;
extern S2 media_playback_state;
extern volatile u8 system_save_live[];extern u8 media_entry_table[];
extern s32 (*scene_api[])(void),(*fade_api[])(s32),(*pad_api[])(s32);
typedef struct {s32(*f0)();s32(*f1)();s32(*f2)();s32(*f3)();s32(*f4)(s32,s32);s32(*f5)();s32(*f6)();s32(*f7)();s32(*f8)();s32(*f9)();s32(*f10)();s32(*f11)();s32(*f12)();s32(*f13)();s32(*f14)();s32(*f15)();} VT;extern VT media_playback_api;
extern void media_playback_init(u16,s32,s32,s32),media_playback_setup_noop(void),event_hook_dispatch(s32,u16);
extern s32 audio_lookup_alt_volume(s32,u8);
extern s32 media_playback_step_fade(void),texture_init_resident_assets_step(void);
s32 media_playback_tick(u8 arg0) {
u16 kind=media_playback_state.kind; s32 value;u16 timer;u8 setting;s32 (*cb)(s32,s32);
if(kind>=5){media_playback_init(255,0,0,0);return 1;}
switch(media_playback_state.state){
case 0:
scene_api[7]();
media_playback_api.f1(media_entry_table,media_playback_state.arg);
media_playback_api.f3(media_playback_state.kind,media_playback_state.sub,media_playback_state.arg2);
media_playback_api.f15((u8)media_playback_state.opt);
media_playback_setup_noop();media_playback_state.busy=0;media_playback_state.state=1;media_playback_state.timer=0;
case 4:ret:return 0;
case 1:
if(!media_playback_state.busy){
if(kind==0){setting=system_save_live[0x15f4];if(setting>=8)value=(s16)audio_lookup_alt_volume(0,setting);else value=(s16)audio_lookup_alt_volume(0,7);}
else {value=audio_lookup_alt_volume(0,system_save_live[0x15f4]);}
media_playback_api.f4(0,value);
media_playback_state.busy=1;media_playback_state.state=2;
}goto ret;
case 2:
if(media_playback_api.f11() && !media_playback_state.ready && media_playback_step_fade())media_playback_state.ready=1;
media_playback_api.f8();
if(media_playback_state.ready==1 && !media_playback_state.done){
if(!arg0){if((media_playback_state.timer=(u16)(media_playback_state.timer+1))>=51){if(pad_api[4](0)&media_playback_state.mask)goto finish;goto cap;}}
else {finish:media_playback_api.f5();fade_api[4](media_playback_state.handle);media_playback_state.done=1;cap:media_playback_state.timer=51;}
}
if(media_playback_api.f10()){media_playback_state.state=3;media_playback_state.busy=0;fade_api[4](media_playback_state.handle);}goto ret;
case 3:media_playback_api.f7();media_playback_state.state=5;event_hook_dispatch(5,media_playback_state.kind);goto ret;

case 5:if(texture_init_resident_assets_step()){media_playback_state.state=0;media_playback_init(255,0,0,0);scene_api[6]();return 1;}goto ret;
default:goto ret;
}return 0;
}
