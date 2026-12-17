extern void aixp_lock(void);
extern void aixp_unlock(void);
extern void *memset(void *,s32,u32);
extern s32 aix_demux_init_refcount;
extern u8 aix_demux_pool[];
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void aix_demux_destroy(void *p) {aixp_lock(); if(p)memset(p,0,0x33c);aixp_unlock();}
void aix_demux_set_phrase_work(void *p,s32 a,s32 b) {s32 n=(b-64)/16; union {u32 v;struct{u32 low:6;u32 high:26;} bits;} align; u32 v; align.v=a+63;align.bits.low=0;v=align.v; if((a!=0)|(b<128)){F(p,volatile s32,0x2b4)=4;F(p,volatile s32,0x2b8)=(s32)((u8*)p+0x2bc);}F(p,volatile s32,0x2b8)=v;F(p,volatile s32,0x2b4)=n;}
void aix_demux_start(void *p){aixp_lock();F(p,volatile u8,1)=1;F(p,volatile s32,0x338)=0;F(p,volatile s32,0x10)=0;F(p,volatile s32,8)=0;F(p,volatile s32,12)=0;F(p,volatile u8,5)=0;F(p,volatile s32,0x334)=0;aixp_unlock();}
void aix_demux_pool_finish(void){aixp_lock();if(--aix_demux_init_refcount==0)memset(aix_demux_pool,0,0xcf0);aixp_unlock();}