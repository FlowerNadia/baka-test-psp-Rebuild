typedef struct {u8 p0[4]; s32 state; u8 p8[4]; u8 c; u8 d; u8 e; u8 pad[0x43c-15]; u8 init; u8 pad2[7]; float alpha[12]; s16 timer[12]; u8 active[9];} Fade;
extern Fade dialogue_script_state;
extern struct {void (*cb[22])(void);} scene_api;
extern void script_image2_clear_area(s32);
void script_op_stagger_out(void){
 s32 i,n;
 dialogue_script_state.c=0; dialogue_script_state.e=0;
 if(!dialogue_script_state.init){
 for(i=0;i<9;i++){dialogue_script_state.alpha[i]=1.0f;dialogue_script_state.timer[i]=i*4;}
 dialogue_script_state.init=1;return;
 }
 n=0;
 for(i=0;i<9;i++){
 if(--dialogue_script_state.timer[i]<=0){
 dialogue_script_state.timer[i]=0;
 if(dialogue_script_state.active[i]){
 dialogue_script_state.alpha[i]-=0.02f;
 if(dialogue_script_state.alpha[i]<0.0f){dialogue_script_state.active[i]=0;dialogue_script_state.alpha[i]=0.0f;}
 n++;
 }}
 }
 if(!n){dialogue_script_state.state+=2;script_image2_clear_area(dialogue_script_state.state);scene_api.cb[8]();}
}