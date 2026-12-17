void cri_zero_memory(char*,s32); s32 libc_strchr(char*,s32); s32 cri_snprintf(char*,s32,char*,...);
void cri_copy_path_if_fits(char*,s32,char*); void cri_append_cstring_checked(char*,s32,char*);
s32 crifs_get_path_size64(char*,s64); void cri_report_error_code(void*,char*);
extern char D_0895154C[],D_08951554[],D_0895155C[],D_08951568[],crifs_base_path[],crifs_stream_pool[],D_089515B8[];
extern volatile s32 crifs_stream_pool_refcount; extern char *D_08AE6AA8;
void crifs_format_id_path(char *name,u16 id,char *buf,s32 n) { cri_zero_memory(buf,n); if(name) { if(libc_strchr(name,':'))cri_snprintf(buf,256,D_08951554,name,id);else cri_snprintf(buf,256,D_0895155C,name,id); } else cri_snprintf(buf,256,D_0895154C,id); }
void crifs_acquire_stream_pool(void){ crifs_stream_pool_refcount++; if(crifs_stream_pool_refcount==1){D_08AE6AA8=D_08951568;cri_zero_memory(crifs_base_path,256);cri_zero_memory(crifs_stream_pool,1600);}}
void crifs_prepend_base_path(char *d,s32 n,char *p){*d=0;if(!p || !*p)cri_copy_path_if_fits(d,n,crifs_base_path);else if((*p=='\\')|(*p=='/'))cri_copy_path_if_fits(d,n,p);else {cri_copy_path_if_fits(d,n,crifs_base_path);cri_append_cstring_checked(d,n,p);}}
s32 crifs_get_path_size_capped(char *p){s32 r;if(!p){cri_report_error_code(p,D_089515B8);return 0;}r=crifs_get_path_size64(p,-2LL);return r<0?0x7ffff800:r;}