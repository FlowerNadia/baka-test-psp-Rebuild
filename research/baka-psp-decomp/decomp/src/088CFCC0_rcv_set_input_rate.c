extern void memset(void*,s32,s32);
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void aix_init_single_track_fallback(void*p){s32 x=F(p,s32,0x218);memset(p,0,0x280);F(p,s32,0x218)=x;F(p,s16,0x262)=1;F(p,s8,12)=1;F(p,s32,0x210)=1;F(p,s32,0x25c)=1;F(p,s16,0x260)=0;F(p,s16,0x264)=0;F(p,s16,0x266)=0;}
extern void aixp_enter_noop(void),aixp_lock(void),aixp_unlock(void),aixp_leave_noop(void),aixp_report_error(char*),adxt_SetOutVol(s32,s32);
extern char D_0894ED28[],D_0894ED50[];
void aixp_set_track_volume(void*p,s32 i,s32 v){aixp_enter_noop();aixp_lock();if(!p)aixp_report_error(D_0894ED28);else if(i>=32)aixp_report_error(D_0894ED50);else{F(p,s32,0x1f4+i*4)=v;adxt_SetOutVol(F(p,s32,16+i*4),F(p,s32,0x1f0)+v);}aixp_unlock();aixp_leave_noop();}
void rcv_compute_q15_step(void*p){s32 a=F(p,s32,0x34),b;if(a>0){b=F(p,s32,0x38);if(b>0){while((a>0x8000)|(b>0x8000)){a>>=1;b>>=1;}if(b>0)F(p,s32,16)=(a<<15)/b;}}}
extern void rcv_report_error(char*);extern s32 rcv_get_state(void*);extern char D_0894F200[],D_0894F238[],D_0894F284[];
void rcv_set_input_rate(s32*p,s32 v){if(!p)rcv_report_error(D_0894F284);else if(v<=0)rcv_report_error(D_0894F200);else if(rcv_get_state(p)==1)rcv_report_error(D_0894F238);else p[13]=v;}
