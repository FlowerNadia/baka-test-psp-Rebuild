extern f64 cri_error_set_module_pointer(void);extern char D_0895449C[];extern s32 D_08AE78FC;extern char *D_08AE7A0C;
static inline void publish(s32 *p,s32 a,char **q,char *s){*p=a;*q=s;}
void cri_error_set_callback(s32 a){cri_error_set_module_pointer();publish(&D_08AE78FC,a,&D_08AE7A0C,D_0895449C);}