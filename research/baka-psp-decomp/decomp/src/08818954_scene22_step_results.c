typedef struct {u8 mode,state,pad[9],flag; s16 a,b,c; u8 pad2[2],id;} State;
extern State D_0896ABFC;
extern u8 scenario_session[];
extern u16 D_08930CC8[],D_08930CE0[];
extern s32 (*pad_api[])(s32);
typedef s32 (*Step)(s16*,s32,s32);
extern Step D_0893C00C[];
extern s32 slot_prepare_and_show(s32,u16,s32);
extern void voice_play_group_for_character(s32,u8);
extern void sound_play_rotating_effect(s32);
void scene22_step_results(void){
 s32 n=0; s32 buttons=pad_api[4](0); u8 id;
 switch(D_0896ABFC.state){
 case 0:
 if(D_0893C00C[18](&D_0896ABFC.a,8,255))n=1;
 if(D_0896ABFC.a>=129){
 if(D_0893C00C[18](&D_0896ABFC.b,8,255))n++;
 }
 if(n>=2)D_0896ABFC.state=1;
 break;
 case 1:
 id=scenario_session[scenario_session[0x841]+0xD9C];
 if(D_0896ABFC.id==id){
 if(slot_prepare_and_show(2,D_08930CC8[id],16))n=1;
 }else{
 if(slot_prepare_and_show(2,D_08930CE0[id],16))n=1;
 }
 if(n){
 if(D_0896ABFC.flag)voice_play_group_for_character(82,id);
 else voice_play_group_for_character(83,id);
 D_0896ABFC.state=2;
 }break;
 case 2:
 if(D_0893C00C[18](&D_0896ABFC.c,8,255))D_0896ABFC.state=3;
 break;
 case 3:
 if(buttons&0x2000){sound_play_rotating_effect(0);D_0896ABFC.state=4;}break;
 default:D_0896ABFC.state=0;D_0896ABFC.mode=3;break;
 }
}