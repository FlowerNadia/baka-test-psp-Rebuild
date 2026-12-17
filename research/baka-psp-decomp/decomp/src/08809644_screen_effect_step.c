typedef struct {u8 p[0x1bc];u8 a,b;u16 c;u8 q[0x38];u8 x,y;u16 z;u16 w;} InitState;
extern InitState dialogue_script_state;
extern void (*D_0895770C[])(void);
extern s32 (*D_08957718[])(u8);
extern s32 (*D_08957700[])(u8,u16);
extern void *memset(void*,s32,u32);
void screen_effect_draw(void){s32 n=dialogue_script_state.a;if(n<3)D_0895770C[n]();}
s32 screen_effect_step(s32 a){s32 v=a&255; s32 (*f)(s32,s32,void*);if(dialogue_script_state.a>=3)return 1;f=(void*)D_08957718[dialogue_script_state.a];return f(v,v,f);}
s32 screen_effect_start(s32 a,s32 b,s32 c){s32 n=a&255,v=c&65535;s32(*f)(s32,s32,void*,s32);if(n>=3)return 1;f=(void*)D_08957700[n];return f(b&255,v,f,v);}
void screen_effect_set(u8 a,u8 b,u16 c){memset(&dialogue_script_state.x,0,0x1c);dialogue_script_state.x=a;dialogue_script_state.a=a;dialogue_script_state.y=b;dialogue_script_state.b=b;dialogue_script_state.w=c;dialogue_script_state.c=c;}
