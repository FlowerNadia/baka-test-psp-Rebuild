extern u8 system_save_live[];
extern s32 scenario_session;
extern struct {u16 a,b,index;u8 pad[106];} game_runtime_flags;
extern s32 bitset_test_bounded(void*,s32,s32);
extern void bitset_set_bounded(void*,s32,s32);
extern void stub_ret0_choice(void*,s32,s32);
extern s32 scenario_read_flag_index(u16,s32);
void choice_record_selection_stub(s32 a,s32 b){s32 x=(u16)a,y=(u8)b;stub_ret0_choice(system_save_live+0x13C0,x,y);}
s32 system_flag10_test(s32 a){s32 x=(u16)a;return bitset_test_bounded(system_save_live+0x13A0,x,10);}
void scenario_mark_read(s32 a){u16 x=a;s32 v=scenario_read_flag_index(game_runtime_flags.index,(u16)scenario_session);bitset_set_bounded(system_save_live+0x11A0,v,0x39D);scenario_session=x;}
void system_flag10_set(s32 a){s32 x=(u16)a;bitset_set_bounded(system_save_live+0x13A0,x,10);}
