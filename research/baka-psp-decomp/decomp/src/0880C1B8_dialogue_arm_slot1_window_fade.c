typedef struct {u8 pad[0x1D8];u16 a,b;u8 pad2[0x85];u8 flag,timer;} State;extern State dialogue_script_state;extern u8 scenario_session[];extern u16 D_08930A08[];
extern s32 scenario_step_grid_intensity(s32);extern void slot_record_clear(s32);extern s32 event_hook_query(s32,s32);
s32 scenario_stop_grid_effect_step(u8 a){if(a||scenario_step_grid_intensity(0)){dialogue_script_state.a=0;dialogue_script_state.b=0;return 1;}return 0;}
static inline void pair(u16*p,u16 value,u16 max){p[0]=value;if(value<max)p[1]=value;}
static inline void set_record(u8 a,u16 value,u16 max){if(a<7){u16*p=(u16*)((u32)a*4+(u32)(scenario_session+0x60));pair(p,value,max);}}
static inline void set_shared(u16 value,u16 max){u16*p=(u16*)(scenario_session+0xA8);p[0]=value;if(value<max)p[1]=value;}
void dialogue_slot_set_id(u8 a,u16 b){set_record(a,b,D_08930A08[a]);if(a>=3&&a<7)set_shared(b,D_08930A08[a]);}
void dialogue_slot_clear(u8 a){if(a<7){slot_record_clear(a);set_record(a,65535,D_08930A08[a]);}}
s32 dialogue_arm_slot1_window_fade(u8 a,u16 b){s8 n;s32 ret;State*p;if(!scenario_session[0x144]&&a==1&&b<0x56){ret=1;p=&dialogue_script_state;p->flag=ret;n=40;if(event_hook_query(1,b))n=20;p->timer=n;return ret;}return 0;}