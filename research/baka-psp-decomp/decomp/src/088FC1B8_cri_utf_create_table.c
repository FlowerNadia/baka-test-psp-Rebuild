typedef struct {volatile s32 a,b,c;} Alloc;
typedef struct {s32 self; Alloc alloc; s32 arg;char gap[32];s32 zero;char gap2[32];s32 raw;s32 zero2;} Handle;
extern char D_08954AAC[],D_08954AB8[],D_08954AC0[],D_08954AC8[],D_08954AD4[];
extern s32 D_08AE7BB4;
extern void* cri_utf_alloc(Alloc*,s32,char*,s32,s32);
extern void* cri_utf_align_up(void*,s32);
extern void* memset(void*,s32,s32);
extern void cri_report_error_code(void*,char*,s32);
extern s32 cri_utf_peek_column_count(s32,s32);
extern s32 cri_utf_init_table(Handle*,void*,s32,void*,void*,s32,s32,Alloc*,s32);
extern void cri_utf_close(Handle*);
Handle* cri_utf_create_table(Alloc*a,s32 b,s32 c,s32 d){
 void* raw;Handle*h; s32 n,size;void*raw2;void*data;
 if(!a){cri_report_error_code(a,D_08954AAC,-2);return 0;}
 raw=cri_utf_alloc(a,96,D_08954AB8,16,b);
 if(!raw)goto alloc_failed;
 memset(raw,0,96);h=cri_utf_align_up(raw,16);
 n=cri_utf_peek_column_count(c,d);size=n*40;
 raw2=cri_utf_alloc(a,size,D_08954AC0,16,b);
 if(raw2){memset(raw2,0,size);data=cri_utf_align_up(raw2,16);
 if(cri_utf_init_table(h,raw,n,data,raw2,c,d,a,b))return h;
 cri_utf_close(h);return 0;}
 h->raw=(s32)raw;h->self=(s32)&h->alloc;h->alloc.a=a->a;h->alloc.b=a->b;h->alloc.c=a->c;h->arg=b;h->zero=0;h->zero2=0;
 cri_utf_close(h);if(D_08AE7BB4)cri_report_error_code(0,D_08954AC8,-3);return 0;
alloc_failed:if(D_08AE7BB4)cri_report_error_code(0,D_08954AD4,-3);return 0;
}
