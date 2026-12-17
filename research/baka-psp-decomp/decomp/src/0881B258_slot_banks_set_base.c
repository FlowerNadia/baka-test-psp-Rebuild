typedef struct {s16 count,other;s32 base;u16(*data)[2];s32 pos;} Queue16;
extern Queue16 D_089587E0[];
extern u8 D_0896AC30[];
extern u8 D_9C000[];
extern void slot_banks_reset(void);
extern void bitset_set_bounded(void*,s32,s32);
typedef struct {u8 bytes[5680];} Flags;
extern Flags system_save_live;
extern struct {u16 a,b,index;u8 pad[106];} game_runtime_flags;
typedef struct {u16 a,b,offset,count,c,d;} Rec;
extern Rec D_08931090[];
extern s32 slot_cache_lookup_address(s32,s32,s32);
void slot_cache_record_block(s32 a,s32 b,s32 c){Queue16*p=&D_089587E0[c&255];s16 val=b;s32 k=a&255;s32 old=p->pos;if(D_0896AC30[0x3B1]){s32 n=old+1;p->pos=n;if(n>=p->count)p->pos=0;{s32 v=k;if(v!=5&&k>=3&&k<7)v=3;p->data[old][0]=v&255;p->data[old][1]=val;}}}
void slot_banks_set_base(s32 a){slot_banks_reset();D_089587E0[0].base=a;D_089587E0[1].base=a+0x30000;D_089587E0[2].base=a+0x70000;D_089587E0[3].base=a+(s32)D_9C000;}
void scenario_local_flag_set(s32 a){s32 x=(u16)a;u16 i=game_runtime_flags.index;if(i<85){Rec*r=&D_08931090[i];u16 c=r->count;if(c&&x<c){x=(u16)(r->offset+x);bitset_set_bounded(&system_save_live.bytes[0xA0],x,0xAC3);}}}
s32 slot_find_cached_block(s32 a,s32 b){s32 i=a&255;s32 j=b&65535;if(i<7)return slot_cache_lookup_address(i,(s16)j,(s16)j);return 0;}