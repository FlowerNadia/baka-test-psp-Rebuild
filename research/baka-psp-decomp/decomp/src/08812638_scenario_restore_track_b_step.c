extern s32 scenario_session;extern s32 script_transition_track_b_step(s32,s32);
#define F (*(u16*)((u8*)&scenario_session+0xA4))
s32 scenario_restore_track_b_step(void){if((s32)F<1){if(script_transition_track_b_step(F,0)==0)return 0;}return 1;}