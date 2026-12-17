typedef char *va_list;
extern char D_7FFFFFFF;
extern s32 libc_default_reent;
extern u32 libc_vfprintf_dispatch(void*,const char*,void*);
typedef struct {char *ptr;s32 cnt;u32 size;u16 flags,pad;char *base;u32 size2;s32 rest[16];} Stream;
u32 libc_sprintf(char *a,const char *fmt,...){
 Stream s;va_list ap;ap=__va_start();
 s.ptr=a;s.flags=0x208;s.base=a;s.size=(u32)&D_7FFFFFFF;s.size2=(u32)&D_7FFFFFFF;s.rest[15]=libc_default_reent;
 {u32 r=libc_vfprintf_dispatch(&s,fmt,ap);*s.ptr=0;return r;}
}
u32 libc_format_bounded(char *a,u32 n,const char *fmt,...){
 Stream s;va_list ap;u32 r;ap=__va_start();
 s.ptr=a;s.flags=0x208;s.base=a;s.size=n;s.size2=n;s.rest[15]=libc_default_reent;
 r=libc_vfprintf_dispatch(&s,fmt,ap);
 if(r<n){*s.ptr=0;return r;}if(n<r)r=-1;return r;
}
extern s32 audio_channel1_transition_step(s32,s32),audio_channel0_transition_step_default(s32,s32,s32);
s32 audio_transition_both_to_sentinel(u8 a){
 s32 t=audio_channel1_transition_step(0xffff,1);
 if((u8)(t+audio_channel0_transition_step_default(0xffff,a,255))<2)return 0;return 1;
}
typedef struct {u8 pad[0xb2];u8 mode;u8 padb3[15];s16 state;u8 padc4[24];u8 flag;} Glob;
extern Glob options_scene_state;
extern u8 system_save_live[];
extern void (*options_row_handlers[])(void);
extern void options_reset_sublist_layout(void),sound_play_rotating_effect(s32);
s32 options_enter_voice_sublist(void){
 if(options_scene_state.state==0 && options_scene_state.mode==4 && system_save_live[0x15f8]==2){
 options_reset_sublist_layout();options_scene_state.flag=1;options_row_handlers[4]();sound_play_rotating_effect(0);
 }return 0;
}