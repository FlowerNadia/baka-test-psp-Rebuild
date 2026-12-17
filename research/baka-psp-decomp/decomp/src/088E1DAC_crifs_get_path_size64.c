extern void crifs_format_id_path(char*,u16,char*,s32),adxt_start_filename_loop(void*,char*);
extern void *memset(void*,s32,u32);
extern void crifs_build_full_path(char*,s32,char*);
extern s32 crifs_resolve_binder(char*,s32*);
extern void cri_binder_get_size_by_path(s32,s32,s64*);
extern void cri_report_error_code(s32,char*,s32);
extern char D_0895180C[],D_08951818[];
s64 crifs_get_path_size64(char*);
void adx_start_seamless_stream_by_id(void*p,char*a,u16 id){char buf[256];crifs_format_id_path(a,id,buf,256);adxt_start_filename_loop(p,buf);}
s32 crifs_get_path_size_high(char*p){if(p)return (s32)(crifs_get_path_size64(p)>>32);cri_report_error_code(0,D_0895180C,-2);return 0;}
s32 crifs_get_path_size_low(char*p){if(p)return (s32)crifs_get_path_size64(p);cri_report_error_code(0,D_08951818,-2);return 0;}
s64 crifs_get_path_size64(char*p){struct{char buf[256];s32 value; s64 result;} l;l.value=0;memset(l.buf,0,256);crifs_build_full_path(l.buf,256,p);cri_binder_get_size_by_path(crifs_resolve_binder(l.buf,&l.value),l.value,&l.result);return l.result;}