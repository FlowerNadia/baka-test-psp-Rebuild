void adx_enter_noop(void); void adx_leave_noop(void); void adx_report_error(const char *);
s32 adxsjd_get_ainf_data(void *); s32 adxsjd_get_ainf_pan(void *, s32); s32 adxsjd_get_ainf_volume(void *);
extern char D_0894A27C[];
typedef struct {s32 pad; void *handle;} Handle;
s32 adxt_get_ainf_data(Handle *p){s32 r;adx_enter_noop();r=adxsjd_get_ainf_data(p->handle);adx_leave_noop();return r;}
s32 adxt_get_ainf_pan(Handle *p,s32 a){s32 r;adx_enter_noop();r=adxsjd_get_ainf_pan(p->handle,a);adx_leave_noop();return r;}
s32 adxt_get_ainf_volume(Handle *p){s32 r;adx_enter_noop();r=adxsjd_get_ainf_volume(p->handle);adx_leave_noop();return r;}
s32 adxt_GetOutVol(void *p){s32 r=0;adx_enter_noop();if(p)r=*(s16*)((u8*)p+0x40);else adx_report_error(D_0894A27C);adx_leave_noop();return r;}
