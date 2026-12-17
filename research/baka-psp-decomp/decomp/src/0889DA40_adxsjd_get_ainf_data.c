/* identical to adxsjd_get_ainf_volume (matched), with its names changed by decompdecomp */
typedef struct{u8 x,type;u16 pad;void*p;}Obj;
s32 adxb_get_ainf_length(void*),adxb_get_ainf_data(void*);
s32 adxsjd_get_ainf_data(Obj*p){if(adxb_get_ainf_length(p->p)>0){if((u8)(p->type-2)<2)return adxb_get_ainf_data(p->p);}return 0;}
void adx_enter_noop(void),adx_leave_noop(void),adx_report_error(const char*);void adxsjd_set_progress_callback(void*,s32,s32);extern char D_0894A614[];
void ADXT_SetCbDec(Obj*p,s32 a,s32 b){adx_enter_noop();if(p)adxsjd_set_progress_callback(p->p,a,b);else adx_report_error(D_0894A614);adx_leave_noop();}
s32 adx_parse_base_header(const u16*,s32,s16*,u8*,u8*,u8*,u8*,s32*,s32*,s32*);
typedef struct{s16 a;u8 b,c,d,e;s32 f,g,h;}AdxHeader;
s32 adxt_probe_header_length(const u16*p,s32 n,s32*out){AdxHeader h;if(n<2)return 0;if((u16)((*p>>8)|(*p<<8))!=0x8000)return 0;if(adx_parse_base_header(p,n,&h.a,&h.b,&h.c,&h.d,&h.e,&h.f,&h.g,&h.h)<0)return 0;*out=h.a;return 1;}
s32 adxt_probe_end_marker_size(const u16*p,s32 n,s32*out){s32 r=0;if(n>=2 && (u16)((*p>>8)|(*p<<8))==0x8001){*out=n;r=1;}return r;}
