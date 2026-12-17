extern u8 dialogue_script_state[];
extern void (*D_0895770C[])(void);
extern s32 (*D_08957718[])(u8);
extern s32 (*D_08957700[])(u8,u16);
extern void *memset(void*,s32,u32);
void screen_effect_draw(void){s32 n=dialogue_script_state[0x1bc];if(n<3)D_0895770C[n]();}
s32 screen_effect_step(u8 a){s32 n=dialogue_script_state[0x1bc];if(n>=3)return 1;return D_08957718[n](a);}
s32 screen_effect_start(u8 a,u8 b,u16 c){if(a>=3)return 1;return D_08957700[a](b,c);}
void screen_effect_set(u8 a,u8 b,u16 c){memset(dialogue_script_state+0x1f8,0,0x1c);dialogue_script_state[0x1f8]=a;dialogue_script_state[0x1bc]=a;dialogue_script_state[0x1f9]=b;dialogue_script_state[0x1bd]=b;*(u16*)(dialogue_script_state+0x1fc)=c;*(u16*)(dialogue_script_state+0x1be)=c;}
