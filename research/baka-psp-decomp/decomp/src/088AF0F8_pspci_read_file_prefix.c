extern void memset(void*,s32,s32),pspci_build_path(void*,void*);
extern s32 pspci_classify_device(void*),pspci_open_with_umd_retry(void*,s32,s32,s32);
extern s32 pspci_measure_and_rewind(s32),pspci_read_checked(s32,void*,s32,s32),sceIoClose(s32);
s32 pspci_read_file_prefix(void *path,void *buf){
char name[256];s32 kind,fd;s64 n;
memset(name,0,256);pspci_build_path(path,name);
kind=pspci_classify_device(name);fd=pspci_open_with_umd_retry(name,1,0644,kind);
if(fd<0)return 0;
n=pspci_measure_and_rewind(fd);
if(n>4096)n=4096;
if(pspci_read_checked(fd,buf,n,kind)<0){sceIoClose(fd);return 0;}
sceIoClose(fd);return 1;}