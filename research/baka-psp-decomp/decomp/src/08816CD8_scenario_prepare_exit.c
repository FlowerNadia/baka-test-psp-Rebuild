typedef struct {u8 pad[0x954];u8 state,mode;u8 pad2[0xc5c-0x956];u8 phase;} G16;
typedef struct {u8 pad[2];u8 mode;} G16b;
extern G16 dialogue_script_state;extern G16b scenario_modes;
extern void scenario_reload_noop(void);extern void scenario_clear_modes_and_free_work(void);extern void audio_stop_all_immediate(void);
s32 scenario_prepare_exit(void){
 if(scenario_modes.mode==1){
 switch(dialogue_script_state.mode){
 case 0:case 1:case 2:break;
 case 4:audio_stop_all_immediate();scenario_reload_noop();break;
 default:dialogue_script_state.state=5;dialogue_script_state.phase=6;return 0;
 }
 }else if(scenario_modes.mode==2){scenario_reload_noop();}
 else {scenario_clear_modes_and_free_work();scenario_reload_noop();}
 dialogue_script_state.phase=13;return 0;
}