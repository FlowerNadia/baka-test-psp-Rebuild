/* identical to AIXP_GetNumTrack (matched), with its names changed by decompdecomp */
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void aixp_enter_noop(void),aixp_leave_noop(void),aixp_lock(void),aixp_unlock(void),aixp_report_error(const char*);
s32 aix_demux_get_phrase_count(void*),aix_demux_get_passthrough_mode(void*),aix_demux_get_total_samples(void*),adxt_GetNumSmpl(void*);
void aixp_pause_tracks(void*,s32);
extern char D_0894EC0C[],D_0894EB9C[],D_0894EB60[],D_0894EB38[];
s32 AIXP_GetNumPhrase(void*p){s32 r=-1;aixp_enter_noop();if(p){r=0;if((u8)(F(p,u8,1)-2)<2)r=aix_demux_get_phrase_count(F(p,void*,8));}else aixp_report_error(D_0894EC0C);aixp_leave_noop();return r;}
s32 AIXP_GetNumSmpl(void*p){s32 r=-1;aixp_enter_noop();if(p){r=0;if((u8)(F(p,u8,1)-2)<2){switch(aix_demux_get_passthrough_mode(F(p,void*,8))){case 0:r=aix_demux_get_total_samples(F(p,void*,8));break;case 1:r=adxt_GetNumSmpl(F(p,void*,16));break;default:r=0;break;}}}else aixp_report_error(D_0894EB9C);aixp_leave_noop();return r;}
s32 AIXP_GetStatPause(void*p){s32 r=0;aixp_enter_noop();if(p)r=F(p,s32,0x1ac);else aixp_report_error(D_0894EB60);aixp_leave_noop();return r;}
void aixp_set_pause(void*p,s32 a){aixp_enter_noop();aixp_lock();if(p){F(p,s32,0x1ac)=a;if(F(p,s8,1)!=1)aixp_pause_tracks(p,a);}else aixp_report_error(D_0894EB38);aixp_unlock();aixp_leave_noop();}
