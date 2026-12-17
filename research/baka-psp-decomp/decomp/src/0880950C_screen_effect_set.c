typedef struct {u8 p[0x1bc];u8 a,b;u16 c;u8 q[0x38];u8 x,y;u16 z;u16 w;} InitState;
extern InitState dialogue_script_state;
extern void (*D_0895770C[])(void);
extern s32 (*D_08957718[])(u8);
extern s32 (*D_08957700[])(u8,u16);
extern void *memset(void*,s32,u32);
void screen_effect_draw(void){s32 n=dialogue_script_state.a;if(n<3)D_0895770C[n]();}
s32 screen_effect_step(u8 a){s32 n=dialogue_script_state.a;if(n>=3)return 1;return D_08957718[n](a);}
s32 screen_effect_start(u8 a,u8 b,u16 c){if(a>=3)return 1;return D_08957700[a](b,c);}
void screen_effect_set(u8 a,u8 b,u16 c){memset(&dialogue_script_state.x,0,0x1c);dialogue_script_state.x=a;dialogue_script_state.a=a;dialogue_script_state.y=b;dialogue_script_state.b=b;dialogue_script_state.w=c;dialogue_script_state.c=c;}
