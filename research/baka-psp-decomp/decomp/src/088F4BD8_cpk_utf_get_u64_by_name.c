extern s32 cri_utf_find_column(s32,s32);
extern s32 cri_utf_get_u32(s32,s32,s32);
extern s64 cri_utf_get_u64(s32,s32,s32);
extern void handle_manager_destroy(s32);
extern volatile s32 cri_writer_pool,cri_writer_extra_bytes;
typedef struct { s32 x[8]; } LocalInfo;
extern void cri_utf_get_value(s32,s32,s32,LocalInfo *);
s32 cpk_utf_get_u32_by_name(s32 a,s32 b,s32 c) { s32 t=cri_utf_find_column(a,c); s32 r=0; if(t>=0) r=cri_utf_get_u32(a,b,t); return r; }
s64 cpk_utf_get_u64_by_name(s32 a,s32 b,s32 c) { s32 t=cri_utf_find_column(a,c); s64 r=0; if(t>=0) r=cri_utf_get_u64(a,b,t); return r; }
void *cri_writer_destroy_pool(void) { cri_writer_extra_bytes=0; if(cri_writer_pool) { handle_manager_destroy(cri_writer_pool); cri_writer_pool=0; } return 0; }
s32 cpk_utf_get_blob_by_name(s32 a,s32 b,s32 c,s32 *d) { LocalInfo info; s32 t=cri_utf_find_column(a,c),r=0, out; if(t>=0) { cri_utf_get_value(a,b,t,&info); r=info.x[2]; out=info.x[3]; } else out=-1; *d=out; return r; }