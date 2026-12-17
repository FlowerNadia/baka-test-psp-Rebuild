typedef struct {u8 p0[0x2d];u8 mode;u8 p1[0x841-0x2e];u8 flag;u8 p2[0xd9c-0x842];u8 rec[4];u16 id;u8 a,b;} State;
extern State scenario_session;
extern u8 D_08935F20[];
void *libc_copy_bytes(void*,const void*,u32);
u8 match_get_end_condition_value_4digit(s32);u8 match_get_end_condition_value_2digit(s32);
void session_load_match_preset(s32 a){s32 n=(a&255)*8;libc_copy_bytes(scenario_session.rec,D_08935F20+(scenario_session.mode*24+n),8);scenario_session.a=match_get_end_condition_value_4digit(scenario_session.id&255);scenario_session.b=match_get_end_condition_value_2digit(scenario_session.id&255);scenario_session.flag=0;}