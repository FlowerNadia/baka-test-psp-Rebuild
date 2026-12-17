typedef struct {s32 w0,id;u8 pad[0x7bc];u8 index,previous;} Main40;
typedef struct {u8 pad[0xc60];u8 state,previous;} Mode40;
extern Main40 scenario_session;extern Mode40 dialogue_script_state;
extern void msg_history_reset_write_slot(u8),msg_history_write_record(s32,s32,s32,s32,s32);
extern u8 event_hook_query(s32,s32);extern s32 slot_get_anim_mode(s32),slot_get_speech_mode(s32);
void msg_history_append(u16 a,u16 b,u16 c){s32 x,n;if(a!=65535){if(c==0){scenario_session.id=a;dialogue_script_state.previous=dialogue_script_state.state;dialogue_script_state.state=event_hook_query(2,a&65535);}scenario_session.previous=scenario_session.index;msg_history_reset_write_slot(scenario_session.index);x=slot_get_anim_mode(0);msg_history_write_record(a,b,c,x,slot_get_speech_mode(0));n=scenario_session.index+1;scenario_session.index=n;if((u8)n>=40)scenario_session.index=0;}}