typedef struct {u8 p0[0x34];u16 id;u8 p1[0x78-0x36];u16 id1;u8 p2[0x440-0x7a];u8 slot;u8 p3[3];s32 current,a,b;} S;
extern S audio_manager;extern s16 audio_standard_volume_table[],audio_voice_volume_table[];
void audio_play_stream_id(s32,s32,s32);void audio_play_resident_id(s32,u8,s32,s32);
void audio_play_channel0_if_changed(u16 a,u8 b){if(a!=audio_manager.id){audio_manager.current=audio_manager.a;audio_play_stream_id(0,a,b);}}
void audio_play_stream_from_bank(u8 a,s32 b,u16 c){if(a<12 && (a!=1||c!=audio_manager.id1)&&(b==audio_manager.a||b==audio_manager.b)){audio_manager.current=b;audio_play_stream_id(a,c,0);}}
void sound_play_rotating_effect(u16 a){u8 n;if(audio_manager.slot<4||audio_manager.slot>=7)audio_manager.slot=4;audio_play_resident_id(a,audio_manager.slot,0,0);n=audio_manager.slot+1;audio_manager.slot=n;if((n&255)>=7)audio_manager.slot=4;}
s16 audio_lookup_channel_volume(u8 a,s32 b){s16 r=-960;if(a<12&&b<11){switch(a){case 2:return audio_voice_volume_table[b];case 3:return audio_voice_volume_table[b];default:return audio_standard_volume_table[b];}}return r;}