typedef struct { s32 type,x[3]; } IoKind;
extern s32 cri_psp_io_classify_path(void*,IoKind*);
extern void cri_io_free_handle(void);
s32 cri_psp_io_get_device_id(void *path,s32 *out) { IoKind kind; s32 v,r=cri_psp_io_classify_path(path,&kind);
if(kind.type>=0) { if(kind.type<3) {*out=0;goto done;} v=1; if(kind.type!=3) goto bad; goto storeValue; }
bad: v=-1;
storeValue: *out=v;
done: return r; }
s32 cri_mem_io_get_size(s64 *p,s64 *out) { *out=p[1]; return 0; }
s32 cri_mem_io_close(void) { cri_io_free_handle(); return 0; }
s32 cri_io_open(void *p,s32 a,s32 b,s32 c,s32 *out) {
s32 (*fn)(s32,s32,s32,s32*); s32 r=-1; *out=0;
fn=*(s32 (**)(s32,s32,s32,s32*))((char*)p+12);
if(fn) r=fn(a,b,c,out); return r; }