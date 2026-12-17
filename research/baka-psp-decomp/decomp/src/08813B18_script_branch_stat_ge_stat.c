typedef struct {u32 pad;u16 *script;u32 pad8;u8 flagC,padD,flagE;} ScriptState;
extern ScriptState dialogue_script_state;
typedef struct {u8 pad[0x804];s16 values[4096];} Values;
extern Values scenario_session;
extern s32 script_valid_stat_index(s32);
extern u16 *script_lookup_text_with_hook(u16);
void script_branch_stat_ge_stat(void){s32 a,b;a=dialogue_script_state.script[1];b=dialogue_script_state.script[2];dialogue_script_state.flagC=1;a&=0xfff;dialogue_script_state.flagE=0;b&=0xfff;if(!script_valid_stat_index(a)||!script_valid_stat_index(b)){dialogue_script_state.script+=4;return;}if(scenario_session.values[a]>=scenario_session.values[b])dialogue_script_state.script=script_lookup_text_with_hook(dialogue_script_state.script[3]);else dialogue_script_state.script+=4;}