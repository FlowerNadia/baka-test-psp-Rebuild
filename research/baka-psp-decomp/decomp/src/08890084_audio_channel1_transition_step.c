extern void audio_play_channel1(s32);extern s32 audio_channel_get_current_id(s32),audio_channel_is_fading(s32);
extern u8 system_save_live[];
extern struct {u16 a,b;} D_08935630[];
extern void (*scene_api[])(void);
s32 audio_channel1_transition_step(s32 a,s32 b){
s32 id=a&65535; s32 mode=b&255; s32 result=1;
if(system_save_live[0x15fe]){
if(id<1 && !mode){if(!D_08935630[id].b)goto done;}
scene_api[7]();
if(id==audio_channel_get_current_id(1))goto same;
goto change;
}
done:return result;
same:
if(!audio_channel_is_fading(1)){scene_api[6]();return result;}
goto fail;
change:audio_play_channel1(id);
fail:return 0;
}