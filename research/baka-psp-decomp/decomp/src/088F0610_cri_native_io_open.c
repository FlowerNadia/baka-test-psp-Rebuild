extern s32 libc_cstring_length(const char*);
s32 cri_path_has_edat_suffix(const char*a){s32 n=libc_cstring_length(a);const char*p=a+n;s32 r=0;if(n>=5){char dot=p[-5],e=p[-4],d=p[-3],v=p[-2],t=p[-1];s32 x=0;if((dot=='.')&&((e=='e')|(e=='E'))&&((d=='d')|(d=='D'))&&((v=='a')|(v=='A')))x=((t=='t')|(t=='T'));r=x;}return r;}
extern s32 (**cri_native_io_interface)();
void cri_native_io_close(void){cri_native_io_interface[2]();}
void cri_native_io_open(void){cri_native_io_interface[1]();}
void cri_native_io_getstat(void){cri_native_io_interface[0]();}