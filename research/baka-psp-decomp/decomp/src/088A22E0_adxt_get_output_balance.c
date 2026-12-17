void adx_enter_noop(void); void adx_leave_noop(void); void adx_report_error(const char *);
s32 adxsjd_get_ainf_data(void *); s32 adxsjd_get_ainf_pan(void *, s32); s32 adxsjd_get_ainf_volume(void *);
extern char D_0894A27C[];
typedef struct {s32 pad; void *handle; s32 pad8; void *output; u8 pad10[0x30]; s16 volume; u8 pad42[4]; s16 balance; u8 pad48[0x61]; s8 mode;} Handle;
s32 adxt_get_ainf_data(Handle *p){s32 r;adx_enter_noop();r=adxsjd_get_ainf_data(p->handle);adx_leave_noop();return r;}
s32 adxt_get_ainf_pan(Handle *p,s32 a){s32 r;adx_enter_noop();r=adxsjd_get_ainf_pan(p->handle,a);adx_leave_noop();return r;}
s32 adxt_get_ainf_volume(Handle *p){s32 r;adx_enter_noop();r=adxsjd_get_ainf_volume(p->handle);adx_leave_noop();return r;}
s32 adxt_GetOutVol(Handle *p){s32 r=0;adx_enter_noop();if(p)r=p->volume;else adx_report_error(D_0894A27C);adx_leave_noop();return r;}

extern char D_0894A250[],D_0894A220[];
void adx_output_set_volume(void *,s32);
void adxt_SetOutVol(Handle *p,s32 value) {
 s32 offset;
 adx_enter_noop();
 if(p){
 offset=0;
 p->volume=value;
 if(p->mode==1) offset=adxsjd_get_ainf_volume(p->handle);
 adx_output_set_volume(p->output,p->volume+offset);
 }else adx_report_error(D_0894A250);
 adx_leave_noop();
}
s32 adxt_get_output_balance(Handle *p){s32 r=0;adx_enter_noop();if(p)r=p->balance;else adx_report_error(D_0894A220);adx_leave_noop();return r;}
