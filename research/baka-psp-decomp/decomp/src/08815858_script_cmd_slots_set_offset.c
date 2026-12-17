/* identical to script_cmd_slots_set_rgb (matched), with its names changed by decompdecomp */
typedef struct {u32 unused;u16 *pc;u8 pad[4];u8 active,padD,flag;} Script;
extern Script dialogue_script_state;
extern void script_slots_set_offset(u16,s16,s16);
extern void script_position_slots(u16,s32,s32,s16,s16,s32);
extern void script_set_slot_rgb(u16,s32,s32,s32,s32);
extern void script_slots_start_move(u16,u16,s16,u16);
void script_cmd_slots_set_offset(void){dialogue_script_state.active=1;dialogue_script_state.flag=0;script_slots_set_offset(dialogue_script_state.pc[1],(s16)dialogue_script_state.pc[2],(s16)dialogue_script_state.pc[3]);dialogue_script_state.pc+=4;}
void script_animate_slot_position(void){dialogue_script_state.active=1;dialogue_script_state.flag=0;script_position_slots(dialogue_script_state.pc[1],dialogue_script_state.pc[2]&255,1,(s16)dialogue_script_state.pc[3],(s16)dialogue_script_state.pc[4],dialogue_script_state.pc[5]);dialogue_script_state.pc+=6;}
void script_timed_rgb_command(void){dialogue_script_state.active=1;dialogue_script_state.flag=0;script_set_slot_rgb(dialogue_script_state.pc[1],dialogue_script_state.pc[2]&255,dialogue_script_state.pc[3]&255,dialogue_script_state.pc[4]&255,dialogue_script_state.pc[5]);dialogue_script_state.pc+=6;}
void script_cmd_slots_start_move(void){dialogue_script_state.active=1;dialogue_script_state.flag=0;script_slots_start_move(dialogue_script_state.pc[1],dialogue_script_state.pc[2],(s16)dialogue_script_state.pc[3],dialogue_script_state.pc[4]);dialogue_script_state.pc+=5;}