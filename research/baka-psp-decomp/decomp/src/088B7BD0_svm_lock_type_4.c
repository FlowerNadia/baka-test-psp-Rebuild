typedef struct{void(*fn)(void*);void*arg;} CB;extern CB D_08AE57C8;extern volatile s32 D_08AE57BC;extern volatile s32 D_08AE57C0;
static inline void notify(s32 code){if(D_08AE57C8.fn){D_08AE57C8.fn(D_08AE57C8.arg);if(D_08AE57BC==0)D_08AE57C0=code;D_08AE57BC++;}}
void svm_lock_type_3(void){notify(3);}void svm_lock_type_4(void){notify(4);}void svm_lock_type_5(void){notify(5);}
extern s32 D_0895E504[];
void sj_get_tagged_payload(s8*a,u32*b){s32 n0,n1,n2,n3,n4,n5,n6;b[0]=(u32)(a+16);n0=D_0895E504[a[8]];n1=D_0895E504[a[9]];n2=D_0895E504[a[10]];n3=D_0895E504[a[11]];n4=D_0895E504[a[12]];n5=D_0895E504[a[13]];n6=D_0895E504[a[14]];b[1]=((((((n0*16+n1)*16+n2)*16+n3)*16+n4)*16+n5)*16+n6);}