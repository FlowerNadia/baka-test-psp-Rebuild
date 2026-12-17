/* identical to script_slot_action (matched), with its names changed by decompdecomp */
typedef struct {u32 unused;u16 *pc;u8 pad[4];u8 active,padD,flag;} Script;
extern Script dialogue_script_state;
extern s32 msg_is_fast_forward(void);extern void slot_set_action_by_id(u8,u8);
extern void script_position_slots(u16,s32,s32,s16,s16,s32),script_set_slot_rgb(u16,s32,s32,s32,s32),script_slots_set_mode_value(u16,u16,s16);
void script_action_by_id(void){dialogue_script_state.active=1;dialogue_script_state.flag=0;if(!msg_is_fast_forward())slot_set_action_by_id(dialogue_script_state.pc[1]&255,dialogue_script_state.pc[2]&255);dialogue_script_state.pc+=3;}
void script_set_slot_position(void){dialogue_script_state.active=1;dialogue_script_state.flag=0;script_position_slots(dialogue_script_state.pc[1],dialogue_script_state.pc[2]&255,0,(s16)dialogue_script_state.pc[3],(s16)dialogue_script_state.pc[4],0);dialogue_script_state.pc+=5;}
void script_set_rgb_command(void){dialogue_script_state.active=1;dialogue_script_state.flag=0;script_set_slot_rgb(dialogue_script_state.pc[1],dialogue_script_state.pc[2]&255,dialogue_script_state.pc[3]&255,dialogue_script_state.pc[4]&255,0);dialogue_script_state.pc+=5;}
void script_cmd_slots_set_mode(void){dialogue_script_state.active=1;dialogue_script_state.flag=0;script_slots_set_mode_value(dialogue_script_state.pc[1],dialogue_script_state.pc[2],(s16)dialogue_script_state.pc[3]);dialogue_script_state.pc+=4;}