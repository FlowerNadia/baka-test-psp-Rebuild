extern u8 dialogue_script_state[];
extern void dialogue_writeback_texture_range(s32,s32,s32);
extern void memset(s32,s32,s32);
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void dialogue_flush_page(s32 a,s32 b,s32 c){dialogue_writeback_texture_range(a,0x4800,c&255);dialogue_script_state[13]=0;}
void dialogue_clear_page(s32 a,s32 b){memset(a,0,0x4800);dialogue_script_state[0xc65]=0;dialogue_script_state[0xc64]=0;dialogue_flush_page(a,0,b&255);}
void dialogue_clear_full_texture(s32 a){memset(a,0,0x8000);dialogue_script_state[0xc65]=0;dialogue_script_state[0xc64]=0;dialogue_writeback_texture_range(a,0x8000,0);}
void dialogue_init_labels(void){u8 *p=dialogue_script_state; s32 i=0,n;do{F(p,s8,0x2fc)=0;F(p,s8,0x2fd)=0;F(p,s16,0x2fe)=0;F(p,s16,0x300)=0;F(p,s16,0x302)=0;F(p,s16,0x304)=2;F(p,s16,0x306)=6;F(p,s32,0x30c)=0x1200;i++;p+=0x1c;}while(i<10);F(dialogue_script_state,s32,0x308)=0;F(dialogue_script_state,s32,0x310)=F(dialogue_script_state,s32,0xc9c);p=dialogue_script_state;i=0;n=0x10000;do{F(p,s32,0x324)=n;i++;p+=0x1c;n+=0x8000;}while(i<9);}