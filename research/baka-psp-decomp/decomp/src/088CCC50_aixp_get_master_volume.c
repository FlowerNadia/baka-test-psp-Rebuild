#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern void aixp_enter_noop(void),aixp_leave_noop(void),aixp_lock(void),aixp_unlock(void),aixp_report_error(const char*);
extern s32 svm_try_set_flag(void*);extern void aixp_update_playback_state(void*),adxt_SetOutVol(s32,s32);
extern s32 aixp_service_guard;extern char D_0894EC7C[],D_0894ECA4[],D_0894ECCC[],D_0894ECF4[];
void aixp_service_player(void*p){aixp_enter_noop();if(svm_try_set_flag(&aixp_service_guard)){aixp_update_playback_state(p);aixp_service_guard=0;}aixp_leave_noop();}
s32 aixp_get_master_volume(void*p){s32 r=0;aixp_enter_noop();aixp_lock();if(p)r=F(p,s32,0x1f0);else aixp_report_error(D_0894EC7C);aixp_unlock();aixp_leave_noop();return r;}
void aixp_set_master_volume(void*p,s32 v){s32 i;aixp_enter_noop();aixp_lock();if(p){F(p,s32,0x1f0)=v;for(i=0;i<F(p,s8,3);i++)adxt_SetOutVol(F(p,s32,0x10+i*4),F(p,s32,0x1f0)+F(p,s32,0x1f4+i*4));}else aixp_report_error(D_0894ECA4);aixp_unlock();aixp_leave_noop();}
s32 aixp_get_track_volume(void*p,s32 n){s32 r=0;aixp_enter_noop();aixp_lock();if(p){r=0;if(n<32)r=F(p,s32,0x1f4+n*4);else aixp_report_error(D_0894ECF4);}else aixp_report_error(D_0894ECCC);aixp_unlock();aixp_leave_noop();return r;}