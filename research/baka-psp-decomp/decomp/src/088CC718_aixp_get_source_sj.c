typedef struct {char pad[0x94];s32 val;char pad98[0x12c];s32 status,start,end;} RangeObj;
extern char D_0894EB10[],D_0894EAE8[],D_0894EAC0[],D_0894EA98[];
extern void aixp_enter_noop(void),aixp_leave_noop(void),aixp_lock(void),aixp_unlock(void),aixp_report_error(char*);
s32 aixp_get_source_sj(RangeObj*p){if(!p){aixp_report_error(D_0894EB10);return 0;}return p->val;}
void aixp_get_phrase_loop_range(RangeObj*p,s32*out,s32*len){aixp_enter_noop();if(p){if(out)*out=p->start;if(len)*len=p->end-p->start;}else aixp_report_error(D_0894EAE8);aixp_leave_noop();}
void aixp_set_phrase_loop_range(RangeObj*p,s32 start,s32 len){aixp_enter_noop();if(p){aixp_lock();p->start=start;p->end=start+len;aixp_unlock();}else aixp_report_error(D_0894EAC0);aixp_leave_noop();}
s32 aixp_get_start_phrase(RangeObj*p){s32 r=-1;aixp_enter_noop();if(p)r=p->status;else aixp_report_error(D_0894EA98);aixp_leave_noop();return r;}