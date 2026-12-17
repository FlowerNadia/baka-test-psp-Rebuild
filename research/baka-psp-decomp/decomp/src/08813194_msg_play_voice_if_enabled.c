extern void voice_play_dialogue_id(s32);
typedef struct{u8 pad[0x4e];u16 mode;u8 pad2[0x12a];u16 value;u8 pad3[0xa];u8 selected,p187,active,p189,a,b;u8 pad4[0x90];u8 blocked;} State;
typedef struct{u8 pad[0x15f6];u8 enabled,pad1,mode;u8 pad2[7];u8 flags[256];} Other;
extern State dialogue_script_state;
extern Other system_save_live;
s32 msg_play_voice_if_enabled(u16 a){
    u16 mode;
    s32 two, yes;
    dialogue_script_state.a = 0;
    dialogue_script_state.b = 0;
    mode = dialogue_script_state.mode;
    two = 2;
    yes = 1;
    if(mode != two && a < 0xac3 && dialogue_script_state.selected < 13 && system_save_live.enabled && system_save_live.mode != 1 && (system_save_live.mode != two || system_save_live.flags[dialogue_script_state.selected]) && !dialogue_script_state.blocked){
        voice_play_dialogue_id(a);
        dialogue_script_state.a = yes;
        dialogue_script_state.active = yes;
        dialogue_script_state.b = yes;
    }
    return yes;
}