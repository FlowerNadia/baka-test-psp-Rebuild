typedef struct{u8 x,type;u16 pad;void*p;}Obj;
s32 adxb_get_ainf_length(void*),adxb_get_ainf_volume(void*);
s32 adxsjd_get_ainf_volume(Obj*p){s32 r; s32 ready=adxb_get_ainf_length(p->p);r=0;if(ready>0){if((u32)(u8)(p->type-2)<2u)r=adxb_get_ainf_volume(p->p);}return r;}
void adx_enter_noop(void),adx_leave_noop(void),adx_report_error(const char*);void adxsjd_set_progress_callback(void*,s32,s32);extern char D_0894A614[];
void ADXT_SetCbDec(Obj*p,s32 a,s32 b){adx_enter_noop();if(!p)adx_report_error(D_0894A614);else adxsjd_set_progress_callback(p->p,a,b);adx_leave_noop();}
s32 adx_parse_base_header(const u16*,s32,s16*,u8*,u8*,u8*,u8*,s32*,s32*,s32*);
typedef struct{s16 a;u8 b,c,d,e;s32 f,g,h;}AdxHeader;
s32 adxt_probe_header_length(const u16*p,s32 n,s32*out){AdxHeader h;s32 r=0;if(n>=2 && (u16)((*p>>8)|(*p<<8))==0x8000){if(adx_parse_base_header(p,n,&h.a,&h.b,&h.c,&h.d,&h.e,&h.f,&h.g,&h.h)>=0){*out=h.a;r=1;}}return r;}
s32 adxt_probe_end_marker_size(const u16*p,s32 n,s32*out){s32 r=0;if(n>=2 && (u16)((*p>>8)|(*p<<8))==0x8001){*out=n;r=1;}return r;}
