#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern void memset(void*,s32,s32);
typedef struct {u8 p[12];s8 enabled;u8 p2[0x203];s32 a;u8 p3[4];s32 saved;u8 p4[0x40];s32 b;s16 c,d,e,f;} Init;
void aix_init_single_track_fallback(volatile Init*p){s32 x=p->saved;memset(p,0,0x280);p->saved=x;p->d=1;p->enabled=1;p->a=1;p->b=1;p->c=0;p->e=0;p->f=0;}
extern void aixp_enter_noop(void),aixp_lock(void),aixp_unlock(void),aixp_leave_noop(void),aixp_report_error(char*),adxt_SetOutVol(s32,s32);
extern char D_0894ED28[],D_0894ED50[];
typedef struct {s32 pad[4],tracks[32];u8 pad2[0x160];s32 base,offset[32];} Tracks;
void aixp_set_track_volume(Tracks*p,s32 i,s32 v){aixp_enter_noop();aixp_lock();if(!p)aixp_report_error(D_0894ED28);else if(i>=32)aixp_report_error(D_0894ED50);else{s32 x=p->base+v;s32 t=p->tracks[i];p->offset[i]=v;adxt_SetOutVol(t,x);}aixp_unlock();aixp_leave_noop();}
void rcv_compute_q15_step(void*p){s32 x=F(p,s32,0x34),y,a,b;if(x>0){y=F(p,s32,0x38);if(y>0){b=y;a=x;if((x>0x8000)|(b>0x8000)){do{a>>=1;b>>=1;}while((a>0x8000)|(b>0x8000));}if(b>0)F(p,s32,16)=(a<<15)/b;}}}
