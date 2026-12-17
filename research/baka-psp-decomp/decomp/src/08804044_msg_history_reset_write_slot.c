extern u8 system_save_live[],dialogue_speed_table[];
u8 msg_get_glyph_delay(void){return dialogue_speed_table[system_save_live[0x15f9]*2];}
typedef struct{u16 a,b,c;u8 d,e;u16 f;u8 g,h;} Rec;
typedef struct{u8 pad[0x5e4];Rec r[40];u8 p[1];} State;
extern State scenario_session;
typedef struct{u32 z;u16 *script;u8 pad[0x17c];u16 a;u8 b;u8 p[0x18d];u8 c;} Other;
extern Other dialogue_script_state;
void msg_history_reset_write_slot(void){State*p=(State*)(((u8*)&scenario_session)[0x7c5]*12+(u32)&scenario_session);p->r[0].a=65535;p->r[0].b=0;p->r[0].c=0;p->r[0].d=0;p->r[0].e=0;p->r[0].g=255;}
void msg_history_write_record(u16 a,u16 b,u16 c,u8 d,u8 e){State*p=(State*)(((u8*)&scenario_session)[0x7c5]*12+(u32)&scenario_session);p->r[0].a=a;Other *q=&dialogue_script_state;p->r[0].b=b;p->r[0].c=c;u8 x=q->b;u16 y=q->a;p->r[0].g=x;p->r[0].d=d;p->r[0].e=e;u8 z=q->c;p->r[0].f=y;p->r[0].h=z;}
extern void script_set_local_flag(u16),script_clear_local_flag(u16),script_set_global_flag(u16),script_clear_global_flag(u16);
void script_apply_flag_command(void){u16*p=dialogue_script_state.script;s32 v=p[0];if(v<=0xff72){if(v<=0xff70)return;if(v<=0xff71){script_clear_local_flag(p[1]);return;}script_clear_global_flag(p[1]);}else{if(v<=0xff73){script_set_local_flag(p[1]);return;}if(v<=0xff74){script_set_global_flag(p[1]);return;}}}