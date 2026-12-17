extern s32 bitset_test_bounded(void*,s32,s32);
extern s32 system_save_live;
extern struct {u16 a,b,index;u8 pad[106];} game_runtime_flags;
typedef struct {u16 offset,count,c,d,e,f;} Rec;
extern Rec D_08931090[];
extern void scenario_read_flag_test(s32,s32);
extern s32 scenario_read_flag_index(s32,s32);
void scenario_read_flag_test_current(s32 a){u16 x=a;scenario_read_flag_test(game_runtime_flags.index,x);}
void scenario_read_flag_test(s32 a,s32 b){s32 n=scenario_read_flag_index(a&0xFFFF,b&0xFFFF);void*p=(u8*)&system_save_live+0x11A0;bitset_test_bounded(p,n,0x39D);}
s32 scenario_read_flag_index(s32 a,s32 b){s32 i=a&0xFFFF,j=b&0xFFFF;Rec*r;if(i<85){r=&D_08931090[i];if(j<r->count)goto valid;return 0x39D;}return 0x39D;valid:return (r->offset+j)&0xFFFF;}
s32 scenario_local_flag_in_range(s32 a){if((a&0xFFFF)<(s32)D_08931090[game_runtime_flags.index].count)return 1;return 0;}