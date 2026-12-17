typedef struct {u16 a,b,c;u8 pad[6];volatile s16 d;} Entry;
extern u8 pad_state[];
s16 pad_get_analog_x(s32 n){if(n<=0){Entry*p=(Entry*)(pad_state+4+n*140);return p->d;}return 0;}