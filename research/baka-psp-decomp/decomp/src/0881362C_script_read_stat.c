s32 script_valid_stat_index(s32);
typedef struct {u8 pad[0x804];s16 values[256];} Table1362;
extern Table1362 scenario_session;
s32 script_read_stat(s32 a) {s32 n=a&0xffff&0xfff&0xff;switch(script_valid_stat_index(n)){case 0:return 0;default:return scenario_session.values[n];}}