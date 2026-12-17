typedef struct {u8 pad[0x58]; u16 lo;u16 hi;} FlagA;
void gmo_select_mesh_filter_bit(FlagA*p,u32 n){n=0x10000U<<n;n=__builtin_allegrex_ins(n,0,0,16);if(p) *(u32*)&p->lo=(u32)p->lo|n;}