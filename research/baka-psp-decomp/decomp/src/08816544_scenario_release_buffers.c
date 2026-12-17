extern void scenario_release_noise_overlay(void);extern s32 dialogue_upload_window_assets_step(void);extern s32 scenario_load_member_step(s32,u16);extern void event_hook_dispatch(s32,u16);
struct Slot{u8 pad[0x310];s32 field;};
typedef struct{u8 pad[0xc5c];u8 state;u8 pad2[0xc84-0xc5d];s32 words[11];} Main;
typedef struct{u8 pad[0xb2];u16 field;} Other;
typedef struct{void(*p[3])(s32);void(*release)(s32);} Ops;
extern Ops game_heap_api;extern s32 scenario_work_buffer;extern u8 scenario_modes[8];extern Main dialogue_script_state;extern Other scenario_session;
s32 scenario_wait_before_load(void){if(scenario_modes[0]==1||dialogue_upload_window_assets_step()==1)dialogue_script_state.state=2;return 0;}
void scenario_release_buffers(void){s32 i;Main*p;scenario_release_noise_overlay();p=&dialogue_script_state;if(scenario_work_buffer){game_heap_api.release(scenario_work_buffer);scenario_work_buffer=0;}
dialogue_script_state.words[0]=0;dialogue_script_state.words[1]=0;dialogue_script_state.words[2]=0;dialogue_script_state.words[3]=0;dialogue_script_state.words[4]=0;dialogue_script_state.words[5]=0;dialogue_script_state.words[6]=0;dialogue_script_state.words[7]=0;dialogue_script_state.words[8]=0;dialogue_script_state.words[9]=0;dialogue_script_state.words[10]=0;
i=0;do{((struct Slot*)p)->field=0;i++;p=(Main*)((char*)p+28);}while(i<10);}
s32 scenario_load_and_select(s32 a,u16 b){if(scenario_load_member_step(a,b)){scenario_session.field=b;event_hook_dispatch(0,b);return 1;}return 0;}
void scenario_clear_modes_and_free_work(void){scenario_modes[0]=0;scenario_modes[1]=0;scenario_modes[2]=0;scenario_modes[3]=0;scenario_release_noise_overlay();if(scenario_work_buffer){game_heap_api.release(scenario_work_buffer);scenario_work_buffer=0;}}