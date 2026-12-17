typedef struct {u8 pad[8];u16 held,a,pressed,released;u8 rest[124];} PadRecord;
extern struct {s32 x;PadRecord pads[1];} pad_state;
extern struct {u16 mode;u8 pad[4];u8 b,a; s32 x; s32 value;u8 rest[68];} group7_anim_state;
extern s32 sceCtrlReadBufferPositive(void*,s32);
extern void pad_update_analog(s32),pad_probe_button_bit17(s32),pad_update_buttons(s32);
extern void *memset(void*,s32,s32);
void __attribute__((noinline)) pad_clear_analog_axes(s32 i){if(i<=0){PadRecord*p=&pad_state.pads[i];p->pressed=0;p->released=0;}}
void pad_poll_frame(void){sceCtrlReadBufferPositive((u8*)&pad_state.pads[0]+0x2c,6);pad_clear_analog_axes(0);pad_update_analog(0);pad_probe_button_bit17(0);pad_update_buttons(0);}
u16 pad_get_previous_held(s32 i){if(i<=0)return pad_state.pads[i].held;return 0;}
void group7_anim_configure(s32 a,s32 b,s32 c,s32 d){s32 v=(u16)a;u8 x=c,y=d;if(v>=6)v=0;memset(&group7_anim_state,0,0x38);group7_anim_state.mode=v;group7_anim_state.value=b;group7_anim_state.a=x;group7_anim_state.b=y;}
