typedef struct {u8 pad[4]; u16 *pc; u8 pad8[4]; u8 active; u8 padD; u8 flag;} Script139;
extern Script139 dialogue_script_state;
extern s16 scenario_session[];
s32 script_valid_stat_index(s32);
void scenario_clamp_stats(s32);
void sound_play_rotating_effect(s32);
void script_add_stat(u8 a,u16 b) {
 s32 id; s16 delta;
 id=dialogue_script_state.pc[1];
 delta=dialogue_script_state.pc[2];
 dialogue_script_state.active=1; id &=0xfff; dialogue_script_state.flag=0;
 if(!script_valid_stat_index(id)){dialogue_script_state.pc+=3;return;}
 if(delta<0){
  if((a|b)==0){dialogue_script_state.active=0;sound_play_rotating_effect(1);}
 }
 else if(delta>0){
  if((a|b)==0){dialogue_script_state.active=0;sound_play_rotating_effect(0);}
 } else {dialogue_script_state.pc+=3;return;}
 {s32 v=scenario_session[id+0x402]+delta; scenario_session[id+0x402]=v;scenario_clamp_stats(v);}
 dialogue_script_state.pc+=3;
}