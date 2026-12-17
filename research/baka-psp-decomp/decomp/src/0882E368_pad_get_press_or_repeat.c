typedef struct {volatile u16 a; u16 b,c;u8 pad[6];s16 d;} Entry;
extern u8 pad_state[];
u16 pad_get_press_or_repeat(s32 n){if(n<=0){Entry *p=(Entry *)(pad_state+4+n*140);return p->a;}return 0;}