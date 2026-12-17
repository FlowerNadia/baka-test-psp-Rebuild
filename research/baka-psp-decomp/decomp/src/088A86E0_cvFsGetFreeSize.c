extern s32 libc_cstring_length(const char*),libc_strncmp(const void*,const void*,s32);
extern void cvfs_copy_default_device(char*),libc_copy_bytes(void*,const void*,s32);
extern void (*D_08ADAD2C)(s32,const char*,s32);extern s32 D_08ADAD30;
extern char D_0894AB64[],D_0894AB88[],D_08ADAE80[];
typedef struct {s32 a[3];s32 (*get)(void);} FsOps;
typedef struct {FsOps *ops;char name[12];} Device;
static inline s32 logerr(const char *s) { if(D_08ADAD2C) D_08ADAD2C(D_08ADAD30,s,0); return 0; }
s32 cvFsGetFreeSize(char *name){
char buf[304];s32 result=0,n,i;Device *d;
if(!name || !*name){cvfs_copy_default_device(buf);if(!*buf)return logerr(D_0894AB64);}
else libc_copy_bytes(buf,name,libc_cstring_length(name)+1);
if((n=libc_cstring_length(buf))<=0){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AB64,0);return 0;}
d=(Device*)(D_08ADAE80-4);for(i=0;i<32;i++){
if(!libc_strncmp(buf,(char*)((u32)(i*16)+(u32)D_08ADAE80),n)){
if(d[i].ops){if(d[i].ops->get)result=d[i].ops->get();}
else return logerr(D_0894AB88);
}}
return result;}