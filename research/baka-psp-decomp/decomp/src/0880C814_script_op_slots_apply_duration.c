extern void dialogue_slot_reset_position(u8),dialogue_slot_clear(u8),dialogue_clear_text_for_slot_fade(u8,s32),dialogue_reset_slots(void),script_op_wait_countdown_or_input(s32);
extern s32 dialogue_slot_window_fade_out_step(void),dialogue_slot_window_fade_in_step(void),msg_scaled_step(u16),slot_get_deferred_draw_mode(void),slot_show_image_step(u8,u16,s32);
extern u8 D_08930A00[];
typedef struct {u8 pad0[0x1a0];u8 state;u8 pad1[0xa7];u8 active[7];u8 pad2;u16 ids[7];u8 pad3[0xa1d];u8 prev;} State;
extern State dialogue_script_state;
s32 script_op_slots_apply_duration(s32 unused,u16 id,u8 force){
u8 *table;State *base; s32 value,count=0,i,j,waiting;u8 who;
value=msg_scaled_step(id);
if(force){waiting=0;goto finish;}
if(!dialogue_slot_window_fade_out_step())goto fail;
base=&dialogue_script_state;base->state=base->prev;i=0;table=D_08930A00;
do{who=table[i];
State *active=(State*)((u32)who+(u32)base);
if(active->active[0]==1){State *entry=(State*)((u32)(who*2)+(u32)base);if(slot_show_image_step(who,entry->ids[0],value)){
if(entry->ids[0]==65535)dialogue_slot_reset_position(who);
dialogue_clear_text_for_slot_fade(who,value);
if(who==1){if(slot_get_deferred_draw_mode()){j=0;do{if(base->ids[j]==65535)dialogue_slot_clear((u8)j);j++;}while(j<7);}}
active->active[0]=0;count++;
}}else count++;
i++;}while(i<7);
waiting=count<7;
finish:if(waiting||!dialogue_slot_window_fade_in_step())goto fail;
{s32 state=dialogue_script_state.state;if(state==3||state==5||state==6){dialogue_script_state.prev=3;dialogue_script_state.state=3;}else{if(state==7)script_op_wait_countdown_or_input(1);dialogue_script_state.prev=0;dialogue_script_state.state=0;}}dialogue_reset_slots();return 1;
fail:return 0;
}