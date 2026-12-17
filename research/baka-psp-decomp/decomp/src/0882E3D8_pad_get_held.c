typedef struct {u16 a,b;volatile u16 c;u8 pad[6];s16 d;} Entry; extern u8 pad_state[];
u16 pad_get_held(s32 n){if(n<=0){Entry *p=(Entry *)(pad_state+4+n*140);return p->c;}return 0;}