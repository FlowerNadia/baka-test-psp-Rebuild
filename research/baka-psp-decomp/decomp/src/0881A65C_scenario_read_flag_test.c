typedef struct{u8 bytes[5680];} Flags;
extern Flags system_save_live;
extern s32 bitset_test_bounded(void*,s32,s32),scenario_read_flag_index(s32,s32);
s32 scenario_read_flag_test(s32 a,s32 b){s32 n=scenario_read_flag_index(a&65535,b&65535);return bitset_test_bounded(&system_save_live.bytes[0x11A0],n,0x39D);}