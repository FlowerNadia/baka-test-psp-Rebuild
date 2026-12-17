extern void *memset(void *, s32, u32);
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void scenario_init_record_block(void *p,u16 n){memset(p,255,100);F(p,s32,0x58)=n;memset((u8*)p+0x5c,0,4);F(p,u16,0x60)=65535;F(p,u8,0x62)=0;F(p,u8,0x63)=0;}
void scenario_init_saved_window_state(void *p){s32 i;memset(p,0,0x110);F(p,u8,0)=3;for(i=0;i<7;i++)F(p,u8,4+i)=0;F(p,u8,1)=0;F(p,s32,0x40)=0;}
void scenario_init_saved_effects(void *p){memset(p,0,0x5c);F(p,s16,0)=0;F(p,s16,2)=0;F(p,u8,0x20)=255;}
void scenario_clear_block32(void *p){memset(p,0,0x20);}