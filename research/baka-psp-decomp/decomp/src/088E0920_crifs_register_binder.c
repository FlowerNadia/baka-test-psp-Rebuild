void adxt_start_file(void*,char*); void crifs_format_id_path(char*,u16,char*,s32);
void cri_zero_memory(char*,s32); s32 libc_strchr(char*,s32); s32 cri_snprintf(char*,s32,char*,...);
s32 crifs_resolve_binder(void*,s32); s32 crifs_upsert_binder_locked(void*,void*,s32); void cri_report_error_code(s32,char*); void cri_report_error(s32,char*);
extern char D_0895154C[], D_08951554[],D_0895155C[],D_08951518[],D_08951524[];
void adx_start_range_by_id(void *p,char *a,u16 id) { char buf[256]; crifs_format_id_path(a,id,buf,256); adxt_start_file(p,buf); }
void crifs_format_id_path(char *name,u16 id,char *buf,s32 n) { cri_zero_memory(buf,n); if(name) { if(libc_strchr(name,':')) { cri_snprintf(buf,256,D_08951554,name,id); return; } else { cri_snprintf(buf,256,D_0895155C,name,id); return; } } else cri_snprintf(buf,256,D_0895154C,id); }
s32 crifs_has_registered_prefix(void *p) { return crifs_resolve_binder(p,0)!=0; }
void crifs_register_binder(void *p,void *q) { if(!p || !q) { cri_report_error_code(0,D_08951518); return; } if(!crifs_upsert_binder_locked(p,q,-2)) cri_report_error(0,D_08951524); }