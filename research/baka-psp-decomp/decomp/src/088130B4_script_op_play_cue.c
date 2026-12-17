typedef struct {u8 pad[0x4e];u16 mode;u8 pad2[0x138];s8 f188,f189,f18a,f18b;u8 pad3[0x90];u8 busy;} State;
extern State dialogue_script_state;extern void voice_play_channel3_cue(u16,u8);
s32 script_op_play_cue(u16 a,u8 b){State *p;s32 r=1;if(b<=0){p=&dialogue_script_state;p->f189=0;p->f18b=0;if(p->mode!=2&&p->busy==0&&a<22){voice_play_channel3_cue(a,b);p->f189=r;p->f188=0;p->f18b=r;}}return r;}