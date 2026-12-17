s32 audio_stop_channel(s32); s32 asset_verify_listed_file(void);
extern s32 system_save_live, options_scene_state;
s32 options_install_check(void) {
 s32 r;
 if (asset_verify_listed_file() == 1) {
 audio_stop_channel(0); r=1; audio_stop_channel(1);
 *(s8*)((s8*)&options_scene_state+0xB3)=r; return r;
 }
 *(s8*)((s8*)&system_save_live+0x15FC)=0; return 0;
}