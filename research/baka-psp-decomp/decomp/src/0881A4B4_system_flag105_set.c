/* identical to system_flag105_test (matched), with its names changed by decompdecomp */
extern s32 bitset_set_bounded(void*,s32,s32);
extern void bitset_set_bounded(void*,u16,s32);
typedef struct {u8 bytes[5680];} Flags;
extern Flags system_save_live;
extern struct {u8 bytes[3584];} scenario_session;
extern struct {u16 a,b,index;u8 pad[106];} game_runtime_flags;
typedef struct {u16 a,b,offset,count,c,d;} Rec;
extern Rec D_08931090[];
s32 system_flag105_set(s32 a){s32 x=(u16)a;return bitset_set_bounded(&system_save_live,x,105);}
void system_and_session_flag_set(s32 a){u16 x=a;bitset_set_bounded(&system_save_live.bytes[128],x,85);bitset_set_bounded(&scenario_session.bytes[0xDA4],x,85);}
s32 session_flag_test(s32 a){s32 x=(u16)a;return bitset_set_bounded(&scenario_session.bytes[0xDA4],x,85);}
s32 scenario_local_flag_test(s32 a){s32 x=(u16)a;u16 i=game_runtime_flags.index;if(i<85){Rec*r=&D_08931090[i];u16 c=r->count;if(c&&x<c){x=(u16)(r->offset+x);return bitset_set_bounded(&system_save_live.bytes[0xA0],x,0xAC3);}}return 0;}