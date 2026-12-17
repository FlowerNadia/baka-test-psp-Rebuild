extern u8 D_08935F10[][2],D_08935F20[],scenario_session[];
void *memset(void*,s32,u32);
void *libc_copy_bytes(void*,const void*,u32);
u8 match_get_end_condition_value_4digit(s32 a){return D_08935F10[a&255][0];}
u8 match_get_end_condition_value_2digit(s32 a){return D_08935F10[a&255][1];}
void session_clear_match_setup(void){memset(scenario_session+0xd9c,0,8);}
void session_load_match_preset(s32 a){libc_copy_bytes(scenario_session+0xd9c,D_08935F20+scenario_session[0x2d]*24+(a&255)*8,8);
scenario_session[0xda2]=match_get_end_condition_value_4digit(*(u16*)(scenario_session+0xda0)&255);
scenario_session[0xda3]=match_get_end_condition_value_2digit(*(u16*)(scenario_session+0xda0)&255);
scenario_session[0x841]=0;}