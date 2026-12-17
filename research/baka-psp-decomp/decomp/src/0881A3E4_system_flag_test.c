extern s32 (*D_08957FF0[])(s32);
extern void (*D_08958010[])(s32);
extern struct {u8 bytes[5680];} system_save_live;
s32 bitset_test_bounded(void *p,s32 a,s32 b){s32 n=(u16)a; if(n<(u16)b)return (((s32)((u8*)p)[n>>3])>>(n&7))&1;return 0;}
void event_hook_dispatch(s32 a,s32 b){s32 n=(u8)a; s32 v=(u16)b;if(n<8)D_08958010[n](v);}
s32 event_hook_query(s32 a,s32 b){s32 n=(u8)a;s32 v=(u16)b;if(n<8)return D_08957FF0[n](v);return 0;}
s32 system_flag_test(s32 a){s32 n=(u16)a;return bitset_test_bounded(&system_save_live.bytes[128],n,85);}