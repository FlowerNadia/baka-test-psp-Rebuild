extern s32 libc_sscanf(char*,const char*,void*);
s32 cri_sscanf(char*a,const char*fmt,...){__builtin_va_list ap;__builtin_va_start(ap,fmt);return libc_sscanf(a,fmt,ap);}
extern void cri_error_set_module_pointer(void);
extern void (*D_08AE78FC)(s32,s32,s32,s32);
extern s32 D_08AE7900,D_08AE7904,D_08AE7908;
void cri_error_dispatch(s32,s32,s32,s32,s32) __attribute__((noinline));
void cri_report_error_two_args(s32 a,s32 b,s32 c,s32 d){cri_error_dispatch(a,b,c,d,0);}
void cri_error_dispatch(s32 a,s32 b,s32 c,s32 d,s32 e){
cri_error_set_module_pointer();
if((D_08AE7900==1)&(a==1))D_08AE7908++;
else{D_08AE7904++;if(D_08AE78FC)D_08AE78FC(b,c,d,e);}
}
extern char D_08AE790C[],D_08954638[];
extern char *cri_error_code_string(s32);
extern void cri_copy_path_if_fits(char*,s32,const char*);
extern void cri_append_cstring_checked(char*,s32,const char*);
void cri_report_error_code(s32 a,const char*b,s32 c){
char *p=cri_error_code_string(c);
cri_copy_path_if_fits(D_08AE790C,256,b);
cri_append_cstring_checked(D_08AE790C,256,D_08954638);
cri_append_cstring_checked(D_08AE790C,256,p);
cri_error_dispatch(a,(s32)D_08AE790C,0,0,0);
}