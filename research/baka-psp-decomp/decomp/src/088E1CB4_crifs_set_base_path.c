extern void cri_report_error(void *,char *,...);
extern void cri_zero_memory(char *,s32);
extern s32 libc_cstring_length(char *);
extern s32 crifs_find_after_colon(char *,s32);
extern void cri_copy_path_if_fits(char *,s32,char *);
extern void cri_binder_ensure_trailing_separator(char *,s32,s32,s32);
extern char D_089517C4[],crifs_base_path[256];
void crifs_set_base_path(char *p) {char *buf=crifs_base_path;cri_zero_memory(buf,256);if(!p){crifs_base_path[0]=0;return;}if(crifs_find_after_colon(p,libc_cstring_length(p))){cri_report_error(0,D_089517C4,p);return;}cri_copy_path_if_fits(buf,256,p);cri_binder_ensure_trailing_separator(buf,256,92,47);}