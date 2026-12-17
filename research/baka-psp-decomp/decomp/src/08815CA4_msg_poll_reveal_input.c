typedef struct {u8 p0[15],unkF,p10[2],unk12,p13[0x2d];u32 unk40,p44,unk48;u16 p4c,unk4E;u8 p50[0x1cc],unk21C,p21d[6],unk223,p224[0xa3c],unkC60;} State;
extern State dialogue_script_state;extern u8 system_save_live[];extern u32 msg_skip_hold_ticks;
extern s32 msg_can_start_skip(void),msg_skip_held(void);extern void msg_restore_auto_mode(void);
u8 msg_poll_reveal_input(void){
u32 t;
if(dialogue_script_state.unkF==0){
if(system_save_live[0x15fb]==1){
if(dialogue_script_state.unk12!=0||dialogue_script_state.unk223!=1||msg_can_start_skip()==0||dialogue_script_state.unk40!=512||dialogue_script_state.unk48!=512||dialogue_script_state.unkC60==0||(dialogue_script_state.unk48&1))goto fallback;
dialogue_script_state.unk21C=1;dialogue_script_state.unk4E=2;msg_skip_hold_ticks=0;return 2;
}
if(system_save_live[0x15fb]==2){
if(msg_skip_held()){
t=msg_skip_hold_ticks+1;msg_skip_hold_ticks=t;
if(t>=8){msg_skip_hold_ticks=8;msg_restore_auto_mode();dialogue_script_state.unk21C=1;return 2;}
if(dialogue_script_state.unk12==0){
if(dialogue_script_state.unk223==1&&msg_can_start_skip()!=0&&dialogue_script_state.unk40==512&&dialogue_script_state.unk48==512&&dialogue_script_state.unkC60!=0&&!(dialogue_script_state.unk48&1)){
dialogue_script_state.unk21C=1;dialogue_script_state.unk4E=2;msg_skip_hold_ticks=0;return 2;}goto fallback;}goto fallback;
}msg_skip_hold_ticks=0;goto fallback;}
fallback:if(dialogue_script_state.unk40&0x2000){msg_skip_hold_ticks=0;return 1;}return 0;
}return 0;
}