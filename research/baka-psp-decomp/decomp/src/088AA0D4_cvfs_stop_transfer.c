extern void (*D_08ADAD2C)(s32,const char*,s32); extern s32 D_08ADAD30; extern char D_0894B1D8[],D_0894B1F4[];
typedef s32 (*Fn3)();typedef struct {Fn3 f[26];} Vt3;typedef struct {Vt3 *vt;s32 handle;} File3;
static inline void report3(char *m,s32 n){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,m,n);}
void cvfs_stop_transfer(File3*p){if(!p){report3(D_0894B1F4,0);return;}if(p->vt->f[10])p->vt->f[10](p->handle);else report3(D_0894B1D8,0);}
typedef struct {u8 pad[0x15F5];u8 mode,unk,volume,state;} State3;
extern State3 system_save_live;
extern s32 options_adjust_value(void*,s32,s32,s32),voice_play_group_for_character(s32,s32),audio_set_effect_channels_volume_step(u8),audio_set_channel_volume_step(s32,u8);
s32 options_apply_voice_policy(void){options_adjust_value(&system_save_live.state,2,0,0);if(system_save_live.state==1)voice_play_group_for_character(0x5E,13);else if(system_save_live.state==0)voice_play_group_for_character(0x5F,13);else voice_play_group_for_character(255,255);return 1;}
s32 options_adjust_slot_three_volume(void){s32 i;options_adjust_value(&system_save_live.mode,10,0,0);i=3;do {audio_set_channel_volume_step(i&255,system_save_live.mode);i++;}while(i<4);if(system_save_live.mode==10)voice_play_group_for_character(0x54,255);else if(system_save_live.mode==0)voice_play_group_for_character(0x55,255);else voice_play_group_for_character(255,255);return 1;}
s32 options_adjust_slots_four_to_eleven_volume(void){options_adjust_value(&system_save_live.volume,10,0,0);audio_set_effect_channels_volume_step(system_save_live.volume);return 1;}