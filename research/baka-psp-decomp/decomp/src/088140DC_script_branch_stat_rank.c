typedef struct {u32 unused;u16 *pc;u8 pad[4];u8 active,padD,flag;u8 gap[0x18B-15];u8 gate;u8 gap2[0xC7C-0x18C];u16 x,y;} Script;
extern Script dialogue_script_state;
extern s32 script_test_stat_rank(u16,u16,u16,s16);
extern u16* script_lookup_text_with_hook(u16);
extern void audio_channel_get_time(s32,s32*,s32*);
extern s32 audio_channel_is_playing(s32);
extern void script_push_label(u16);
void script_store_parameter_pair(void){u16 y;dialogue_script_state.active=1;dialogue_script_state.flag=0;dialogue_script_state.x=dialogue_script_state.pc[1];y=dialogue_script_state.pc[2];dialogue_script_state.pc+=4;dialogue_script_state.y=y;}
void script_branch_stat_rank(void){dialogue_script_state.active=1;dialogue_script_state.flag=0;if(script_test_stat_rank(dialogue_script_state.pc[1],dialogue_script_state.pc[2],dialogue_script_state.pc[3],(s16)dialogue_script_state.pc[4]))dialogue_script_state.pc=script_lookup_text_with_hook(dialogue_script_state.pc[5]);else dialogue_script_state.pc+=6;}
void script_wait_audio_threshold(void){s32 x,y;u16 a,b;s32 c;dialogue_script_state.active=0;dialogue_script_state.flag=0;a=dialogue_script_state.pc[1];b=dialogue_script_state.pc[2];c=a&255;audio_channel_get_time(c,&x,&y);if(a>=3 || b<x || (a==2&&!dialogue_script_state.gate)||!audio_channel_is_playing(c))dialogue_script_state.pc+=3;}
void script_push_label_command(void){dialogue_script_state.active=1;dialogue_script_state.flag=0;script_push_label(dialogue_script_state.pc[1]);dialogue_script_state.pc+=2;}
