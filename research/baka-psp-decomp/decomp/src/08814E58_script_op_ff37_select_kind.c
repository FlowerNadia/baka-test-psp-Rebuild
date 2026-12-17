typedef struct {u16 a,b,kind;} Cmd;
typedef struct {s32 a;Cmd*p;u8 gap[4];u8 c;u8 d;u8 e;u8 pad[0x411];u8 kind,flag;} State;
extern State dialogue_script_state;
extern void slot_set_speaker(s32);
void script_op_ff37_select_kind(void){u16 k,v;dialogue_script_state.c=0;dialogue_script_state.e=0;k=dialogue_script_state.p->kind;if(k<5){dialogue_script_state.kind=k;v=dialogue_script_state.p->b;if(v==2||(dialogue_script_state.kind!=0&&v!=65535))dialogue_script_state.flag=v;if(dialogue_script_state.kind==1)slot_set_speaker(3);else if(dialogue_script_state.kind==2)slot_set_speaker(4);else if(dialogue_script_state.kind==3)slot_set_speaker(6);else if(dialogue_script_state.kind==4)slot_set_speaker(254);}else{dialogue_script_state.kind=0;dialogue_script_state.flag=0;}dialogue_script_state.p++;}