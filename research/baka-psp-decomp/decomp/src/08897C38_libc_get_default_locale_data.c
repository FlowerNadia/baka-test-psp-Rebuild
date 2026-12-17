/* identical to audio_restore_resident_bank (matched), with its names changed by decompdecomp */
extern s32 libc_default_reent; extern void libc_get_static_locale_data(s32);
extern u8 scenario_session[]; extern u8 game_runtime_flags[];
void libc_get_default_locale_data(void) { libc_get_static_locale_data(libc_default_reent); }
void scenario_clamp_stats(void) { s32 i=0; u8 *p=scenario_session; do { if(*(s16 *)(p+0x804)<0) *(s16 *)(p+0x804)=0; if(*(s16 *)(p+0x804)>=256) *(s16 *)(p+0x804)=255; i++; p+=2; } while(i<9); }
void scenario_set_launch_parameters(u16 a,u8 b,u16 c,u8 d) { u8 v=0; *(u16 *)(game_runtime_flags+4)=a; if(b<9) v=b; game_runtime_flags[8]=v; *(u16 *)(game_runtime_flags+6)=c; game_runtime_flags[9]=d; *(u16 *)(scenario_session+16)=a; }
s32 voice_clamp_character_index(s32 a) { s32 v=a&255; if(v>=13) v=13; return v; }