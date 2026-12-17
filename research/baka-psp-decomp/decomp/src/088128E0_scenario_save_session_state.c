extern void slot_anim_save_to_session(void);extern void*libc_copy_bytes(void*,const void*,s32);
extern u8 scenario_session[],dialogue_script_state[],game_runtime_flags[];
#define F(x,t,o) (((struct {u8 pad[o];t value;}*)(x))->value)
void scenario_save_session_state(void){
F(scenario_session,u16,0xB2)=F(game_runtime_flags,u16,4);
libc_copy_bytes(scenario_session+0xB8,dialogue_script_state+0x49C,8);
F(scenario_session,u8,0xBE)=0;F(scenario_session,u8,0xBF)=0;
F(scenario_session,u8,0xC0)=F(dialogue_script_state,u8,0xB);
F(scenario_session,u8,0xC1)=F(dialogue_script_state,u8,0x220);
F(scenario_session,s32,0x100)=F(dialogue_script_state,s32,0xC6C);
slot_anim_save_to_session();
F(scenario_session,u16,0xD4)=F(dialogue_script_state,u16,0x264);
F(scenario_session,u16,0xD6)=F(dialogue_script_state,u16,0x266);
libc_copy_bytes(scenario_session+0xD8,dialogue_script_state+0x268,16);
libc_copy_bytes(scenario_session+0xE8,dialogue_script_state+0x278,16);
F(scenario_session,u8,0xFE)=F(dialogue_script_state,u8,0x420);
F(scenario_session,u8,0xFF)=F(dialogue_script_state,u8,0x421);
libc_copy_bytes(scenario_session+0x1D0,dialogue_script_state+0x19C,0x5C);
libc_copy_bytes(scenario_session+0x504,dialogue_script_state+0x20,0x20);
libc_copy_bytes(scenario_session+0x22C,dialogue_script_state+0x95C,0x2D8);
}