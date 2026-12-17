typedef struct {u8 p[0x14];void(*seed)(s32);u32(*random)(u32);u8 p1[0x34];s32(*getseed)(void);} RandomAPI;
typedef struct {u8 p[0x48];s32(*status)(void);} StatusAPI;
extern RandomAPI D_0893C00C;extern StatusAPI scene_api;
extern u32 D_08930EE4[],D_08930D38[];
extern s32 voice_clamp_character_index(s32),voice_enabled_for_character(s32);
extern void audio_stop_channel(s32),voice_play_primary_forced(s32),audio_apply_channel_volume(s32,s32),voice_play_primary_id(s32);
void voice_play_group_for_character(s32 a,s32 b){u32 n; s32 k=a&255,v=b&255,id;
if(k==255 && v==255){audio_stop_channel(2);return;}
if(k>=107)goto done;
if(v==255){D_0893C00C.seed(D_0893C00C.getseed());n=D_0893C00C.random(D_08930EE4[k])&65535;}
else{if(v>=13)goto done;n=voice_clamp_character_index(v)&255;}
if(n<D_08930EE4[k]){id=(D_08930D38[k]+n-33)&65535;if(scene_api.status()==7){voice_play_primary_forced(id);audio_apply_channel_volume(2,-4);}else if(voice_enabled_for_character(n&255)){voice_play_primary_id(id);}else{audio_stop_channel(2);}}
done:;}