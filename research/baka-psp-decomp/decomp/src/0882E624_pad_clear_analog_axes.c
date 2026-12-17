typedef struct {u8 pad[8];u16 held,a,pressed,released;u8 rest[124];} PadRecord;
extern volatile struct {s32 x;PadRecord pads[1];} pad_state;
void pad_clear_analog_axes(s32 i){if(i<=0){volatile PadRecord*base=pad_state.pads;volatile PadRecord*p=base+i;p->pressed=0;p->released=0;}}