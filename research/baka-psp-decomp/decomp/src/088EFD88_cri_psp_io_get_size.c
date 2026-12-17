extern void cri_ms_set_io_busy(s32),cri_ms_unregister_file(void*),cri_io_free_handle(void*),cri_report_error(s32,char*);
extern s32 cri_native_io_close(s32);
extern char D_08953230[];
typedef struct { s32 type,x[3]; } IoKind;
extern s32 cri_psp_io_classify_path(void*,IoKind*);
extern s32 cri_native_io_getstat(void*,void*);
s32 cri_psp_io_close(s32 *p) { if(p[2]==2) cri_ms_set_io_busy(1); if(!p[15] && p[0]>=0) { if(cri_native_io_close(p[0])) cri_report_error(1,D_08953230); p[15]=1; } if(p[2]==2) {cri_ms_unregister_file(p);cri_ms_set_io_busy(0);} cri_io_free_handle(p); return 0; }
s32 cri_psp_io_get_size(s64 *p,s64 *out) { *out=p[3]; return 0; }
s32 cri_psp_io_exists(void *path,s32 *out) {
u8 stat[96]; IoKind kind; s32 r,ret;
if(cri_psp_io_classify_path(path,&kind)!=0) {ret=-1;goto invalid;}
if(kind.type==-1) {ret=-1;goto invalid;}
r=cri_native_io_getstat(path,stat);
if(r!=0) { *out=0; ret=0; if(kind.type==2) ret=(r==(s32)0x80010002)?-11:0; }
else { *out=1; ret=0; }
return ret;
invalid: *out=0; return ret;
}
s32 cri_psp_io_get_device_id(void *path,s32 *out) { IoKind kind; s32 r=cri_psp_io_classify_path(path,&kind); if(kind.type>=0) { if(kind.type<3) *out=0; else *out=kind.type==3?1:-1; } else *out=-1; return r; }