typedef struct{u8 pad[0xa0];u16 a,b,c,d;} G4;extern G4 scenario_session;
typedef struct{u8 pad[0xc];u8 a;u8 padD[7];u8 b;u8 pad15[0x2b];u32 flags;u8 pad44[0x147];u8 mode;u8 pad18c[0x97];u8 c;u8 pad224[0xa40];u8 d,e;} G4b;extern G4b dialogue_script_state;
extern s32 msg_voice_slots_finished(void);extern void dialogue_reset_after_scenario(void),dialogue_reset_slots(void),msg_clear_page(s32);
s32 script_resolve_track_a(u16 a){if(a==0xfff0)return scenario_session.b;if(a==0xffe0)a=scenario_session.a;return a;}
s32 script_resolve_track_b(u16 a){if(a==0xfff1)return scenario_session.d;if(a==0xffe1)a=scenario_session.c;return a;}
s32 msg_voice_wait_ready(u16 a){if((a==0xffda&&(dialogue_script_state.flags&0x2000))||dialogue_script_state.mode==0||(dialogue_script_state.mode==1&&msg_voice_slots_finished()))return 1;return 0;}
void msg_finish_advance(u16 a){dialogue_reset_after_scenario();dialogue_script_state.a=0;dialogue_script_state.c=0;dialogue_script_state.d=0;dialogue_script_state.e=0;if(a==0xfffb){msg_clear_page(0);dialogue_script_state.b=0;}dialogue_reset_slots();}