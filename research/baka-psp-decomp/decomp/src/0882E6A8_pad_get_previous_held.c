typedef struct {u8 pad[8];volatile u16 c;} Entry; extern u8 pad_state[];
s32 pad_get_previous_held(s32 n){if(n<=0){Entry *p=(Entry *)(pad_state+4+n*140);return p->c;}return 0;}