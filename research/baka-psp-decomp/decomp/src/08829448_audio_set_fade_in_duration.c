/* identical to audio_set_fade_out_duration (matched), with its names changed by decompdecomp */
extern u8 audio_manager[];
extern void acs_api_sound_set_fade_in_duration(s32,s32);
void audio_set_fade_in_duration(u8 a,u16 b) {
 volatile s32 *p;
 if(a<12 && b<600) {
 p=(s32 *)((u32)audio_manager+((a<<6)+(a<<2)));
 acs_api_sound_set_fade_in_duration(*p,b);
 }
}