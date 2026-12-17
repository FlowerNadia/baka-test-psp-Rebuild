void* memset(void*,s32,s32);void ahx_synthesis_clear(void*);void*ahx_synthesis_create(void*,s32);
#define W(p,n) (*(s32*)((u8*)(p)+(n)))
#define P(p,n) (*(void**)((u8*)(p)+(n)))
void ahx_decoder_bind_reader(void*p,void*q){void*saved;
W(p,0x1B8)=0;W(p,0x1BC)=0;W(p,0x1C0)=0;W(p,0x1C4)=0;W(p,0x1C8)=0;W(p,0x1CC)=0;W(p,0x1D0)=0;W(p,0x1D4)=0;W(p,0x1D8)=0;W(p,0x1DC)=0;W(p,0x1E0)=0;W(p,0x1E4)=0;saved=P(p,0x1B4);
memset((u8*)p+0x1E8,0,0x3C);memset((u8*)p+0x224,0,0x100);memset((u8*)p+0x324,0,0x100);memset((u8*)p+0x424,0,0x300);memset(P(p,0),0,0x180);memset((u8*)p+0x724,0,0x300);
((u8*)p)[0x1A9]=0;W(p,0x1AC)=0;if(P(p,0x1B4)){void*t=P(p,0x1B4);P(p,0x1B4)=0;ahx_synthesis_clear(t);P(p,0x1B4)=ahx_synthesis_create(saved,0x81C);}P(p,0x1B0)=q;}
