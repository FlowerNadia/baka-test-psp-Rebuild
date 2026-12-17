typedef struct {u32 stamp,buttons;u8 rest[12];} PadSample;
typedef struct {volatile u16 trigger,press,held,previous,old;u8 gap[6];s8 counts[16];u8 gap2[12];PadSample sample;u8 rest[76];} PadState;
extern struct {s32 unused;PadState states[1];} pad_state;
extern s32 pad_snapshot[];
void pad_update_buttons(s32 a){if(a<=0){PadState*p=pad_state.states;p+=a;PadSample*sample=(PadSample*)((u8*)p+44);u32 current=sample->buttons;u32 edge=current&~p->previous;s8*q=p->counts;u32 repeat=0;s32 i=0;do{u32 bit=1U<<i;if((current&bit)!=0){s32 n=*q-1;*q=n;if((s8)n<0){repeat|=bit;*q=4;}}else *q=16;i++;q++;}while(i<16);p->old=p->held;p->trigger=repeat|edge;p->press=edge;p->held=current;p->previous=current;pad_snapshot[0]=p->trigger;pad_snapshot[1]=p->press;pad_snapshot[2]=p->held;}}