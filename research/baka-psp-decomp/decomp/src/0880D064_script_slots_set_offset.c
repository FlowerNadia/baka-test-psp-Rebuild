/* identical to script_slots_set_rgb (matched), with its names changed by decompdecomp */
extern u8 dialogue_script_state[];
extern s32 script_resolve_slot_selector(u16);
extern void script_slot_set_offset(s32,s16,s16);
void script_slots_set_offset(u16 a,s16 b,s16 c){s32 i;if(a==65535){for(i=2;i<7;i++)script_slot_set_offset((u16)i,b,c);}else{s32 n=script_resolve_slot_selector(a);if(n<7)script_slot_set_offset(n,b,c);}}
typedef struct{u8 p[0x972];s16 value;u8 gap[0x49];u8 mode;} RecCE;
void script_slot_set_mode_value(u16 a,u16 b,s16 c){if(a<7){RecCE *p=(RecCE*)(dialogue_script_state+a*104);p->value=c;p->mode=b;}}
typedef struct{u8 p[0x984];u8 r,g,b;u8 gap[0x25];u16 time;u8 gap2[0x10];u16 flags;} RecRGB;
__attribute__((noinline)) void script_slot_set_rgb_fade(u16 selector,u8 r,u8 g,u8 b,u16 time){u16 a=selector;if(a<7){RecRGB *p=(RecRGB*)(dialogue_script_state+a*104);p->r=r;p->g=g;p->b=b;p->time=time;if(time)p->flags|=0x100;}}
void script_set_slot_rgb(u16 a,u8 r,u8 g,u8 b,u16 time){s32 i;if(a==65535){for(i=1;i<7;i++)script_slot_set_rgb_fade((u16)i,r,g,b,time);}else{s32 n=script_resolve_slot_selector(a);if(n<7)script_slot_set_rgb_fade(n,r,g,b,time);}}