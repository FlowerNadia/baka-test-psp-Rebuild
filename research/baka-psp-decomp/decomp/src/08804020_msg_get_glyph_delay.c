extern u8 system_save_live[],dialogue_speed_table[];
u8 msg_get_glyph_delay(void){return dialogue_speed_table[system_save_live[0x15f9]*2];}
typedef struct{u16 a,b,c;u8 d,e;u16 f;u8 g,h;} Rec;
typedef struct{u8 pad[0x5e4];Rec r[40];u8 p[1];} State;
extern State scenario_session;
typedef struct{u32 z;u16 *script;u8 pad[0x17c];u16 a;u8 b;u8 p[0x18d];u8 c;} Other;
extern Other dialogue_script_state;
void msg_history_reset_write_slot(void){Rec*p=&scenario_session.r[((u8*)&scenario_session)[0x7c5]];p->a=65535;p->b=0;p->c=0;p->d=0;p->e=0;p->g=255;}
void msg_history_write_record(u16 a,u16 b,u16 c,u8 d,u8 e){Rec*p=&scenario_session.r[((u8*)&scenario_session)[0x7c5]];p->a=a;p->b=b;p->c=c;p->g=dialogue_script_state.b;p->d=d;p->e=e;p->f=dialogue_script_state.a;p->h=dialogue_script_state.c;}
extern void script_set_local_flag(u16),script_clear_local_flag(u16),script_set_global_flag(u16),script_clear_global_flag(u16);
void script_apply_flag_command(void){u16*p=dialogue_script_state.script;switch(p[0]){case 0xff71:script_clear_local_flag(p[1]);break;case 0xff72:script_clear_global_flag(p[1]);break;case 0xff73:script_set_local_flag(p[1]);break;case 0xff74:script_set_global_flag(p[1]);break;}}