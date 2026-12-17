extern u32 libc_cstring_length(const char *);
extern char *crifs_find_after_colon(const char *, u32);
extern void crifs_prepend_base_path(char *, s32, const char *);
extern char *crifs_get_default_prefix(void);
extern char *cri_copy_path_if_fits(char *, s32, const char *);
extern char *cri_copy_string_if_fits(char *, s32, const char *, s32);
void crifs_build_full_path(char *dst,s32 size,const char *src){s32 len=0;char *end=crifs_find_after_colon(src,libc_cstring_length(src));char *device;if(end){len=end-src;cri_copy_string_if_fits(dst,size,src,len);src+=len;if(!*src)return;}else{device=crifs_get_default_prefix();if(device){len=libc_cstring_length(device);if(len){cri_copy_path_if_fits(dst,size,device);if(dst[len]!=':'){dst[len]=':';dst[len+1]=0;len++;}}}}crifs_prepend_base_path(dst+len,size-len,src);}
