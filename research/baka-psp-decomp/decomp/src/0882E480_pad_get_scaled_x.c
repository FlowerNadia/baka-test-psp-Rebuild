typedef struct {u8 pad[36]; volatile f32 value;} Entry;
extern u8 pad_state[];
f32 pad_get_scaled_x(s32 n){if(n>0)return 0.0f;{Entry*p=(Entry*)(pad_state+4+n*140);return p->value;}}