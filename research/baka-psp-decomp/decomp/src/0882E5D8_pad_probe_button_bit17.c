extern u8 pad_state[];
s16 pad_get_analog_y(s32 n){if(n<=0)return *(s16*)(pad_state+4+n*140+14);return 0;}
f32 pad_get_scaled_x(s32 n){if(n>0)return 0.0f;return *(f32*)(pad_state+4+n*140+36);}
f32 pad_get_scaled_y(s32 n){if(n>0)return 0.0f;return *(f32*)(pad_state+4+n*140+40);}
typedef struct {u32 aux;volatile u32 flags;} FlagState;
void pad_probe_button_bit17(s32 n){if(n<=0){FlagState*p=(FlagState*)(pad_state+4+n*140+44);if(!(p->flags&0x20000))(void)p->flags;}}