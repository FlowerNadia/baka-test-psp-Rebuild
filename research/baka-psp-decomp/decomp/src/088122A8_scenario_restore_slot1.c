typedef struct{u8 pad[0x19c];s16 a,b;u8 c;u8 p1a1[15];u8 state;u8 p1b1;s16 d,result;u8 p1b6[0x750];u8 dispatch;u8 p907[0x363];u8 current;} Global;
extern Global dialogue_script_state;
extern void(*scenario_backlog_handlers[])(void);
typedef struct{u8 p[0x30];s16(*get)(void);} Callbacks;
extern Callbacks scene_api;
void scenario_dispatch_backlog(void){scenario_backlog_handlers[dialogue_script_state.dispatch]();}
void scenario_begin_wave(void){Global*p=&dialogue_script_state;if(p->state!=1){p->a=0;p->b=0;p->c=3;p->d=0;p->state=1;p->result=scene_api.get();}}
typedef struct{u8 p0[0x64];u16 a;u8 p66[0x4a];u16 b;u8 pb2[0x4a];u8 current;u8 pfd[0x21];u8 x;u8 p11f[15];u8 y;u8 p12f[0xa5];u8 state;} Save;
extern Save scenario_session;
extern s32 slot_prepare_and_show(s32,u16,s32);
extern void slot_try_change_anim_mode(s32,u8),slot_set_speech_mode(s32,u8),slot_set_target_anim_mode(s32,u8);

s32 scenario_restore_slot1_slide_source(void){s32 r=1;if(scenario_session.state==2&&(s32)scenario_session.b<105){if(slot_prepare_and_show(1,scenario_session.b,256)==0)return 0;}return r;}
s32 scenario_restore_slot1(void){if((s32)scenario_session.a>=105||slot_prepare_and_show(1,scenario_session.a,256)!=0){if(dialogue_script_state.current!=scenario_session.current)goto update;goto done;}else{return 0;}update:if(dialogue_script_state.current<3)scenario_session.current=dialogue_script_state.current;done:slot_try_change_anim_mode(2,scenario_session.x);slot_set_speech_mode(2,scenario_session.y);slot_set_target_anim_mode(2,scenario_session.x);return 1;}