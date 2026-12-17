extern s32 bitset_test_bounded(void*,s32,s32);
typedef struct {u8 bytes[5680];} Flags;
extern Flags system_save_live;
extern struct {u16 a,b,index;u8 pad[106];} game_runtime_flags;
typedef struct {u16 offset,count,c,d,e,f;} Rec;
extern Rec D_08931090[];
extern void scenario_read_flag_test(s32,s32);
extern s32 scenario_read_flag_index(s32,s32);
void scenario_read_flag_test_current(s32 a){u16 x=a;scenario_read_flag_test(game_runtime_flags.index,x);}
void scenario_read_flag_test(s32 a,s32 b){bitset_test_bounded(&system_save_live.bytes[0x11A0],scenario_read_flag_index((u16)a,(u16)b),0x39D);}
s32 scenario_read_flag_index(s32 a,s32 b){s32 i=(u16)a,j=(u16)b;if(i<85){Rec*r=&D_08931090[i];if(j<r->count)return (u16)(r->offset+j);return 0x39D;}return 0x39D;}
s32 scenario_local_flag_in_range(s32 a){if((u16)a<D_08931090[game_runtime_flags.index].count)return 1;return 0;}