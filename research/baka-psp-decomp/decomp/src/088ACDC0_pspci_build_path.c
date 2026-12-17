extern s32 libc_cstring_length(const char*);
extern void *libc_copy_cstring_padded(void*,const void*,u32);
extern char pspci_directory[],pspci_device_prefix[];
static s32 has_drive(const char *s){
 u32 n=libc_cstring_length(s),i;
 if(n>16)n=16;
 for(i=0;i<n;i++) if(s[i]==':') return 1;
 return 0;
}
s32 pspci_build_path(char *src,char *dst) {
 s32 n,m,i;
 *dst=0;
 if(!has_drive(src)) {
  if(!has_drive(pspci_directory) && !has_drive(src)) { n=libc_cstring_length(pspci_device_prefix); libc_copy_cstring_padded(dst,pspci_device_prefix,n+1); }
  n=libc_cstring_length(pspci_directory); libc_copy_cstring_padded(dst+libc_cstring_length(dst),pspci_directory,n+1);
 }
 m=libc_cstring_length(pspci_directory); n=libc_cstring_length(src);
 if(m+n+1>256)return 0;
 libc_copy_cstring_padded(dst+libc_cstring_length(dst),src,n+1);
 m=libc_cstring_length(dst);
 for(i=0;i<m;i++) if(dst[i]=='\\')dst[i]='/';
 return 1;
}