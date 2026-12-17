extern void adxf_enter(void),adxf_leave(void),adxf_wait_for_open(void*),adx_report_error(char*);
extern s32 adxstmf_get_size_bytes(void*),libc_memcmp(void*,void*,s32);
extern char D_0894E328[],D_0894DE74[],D_08B23AC7[];
extern s32 adxf_begin_partition_load(s32,s32,s32,s32,s32,s32,s32,s32,void*,s32,s32);
typedef struct {s32 x;void*p;} File2;
s32 adxf_get_size_bytes(File2*p){s32 r=-3;adxf_enter();if(!p)adx_report_error(D_0894E328);else{adxf_wait_for_open(p);{s32 n; r=-1;n=adxstmf_get_size_bytes(p->p);if(n<=0x7ffff7ff)r=n;}}adxf_leave();return r;}
typedef union{u32 word;struct{u32 lo:5;u32 hi:27;}bits;} Align2;
s32 adxf_begin_path_partition_bytes(s32 a,s32 b,s32 c,s32 d){s32 r;Align2 p;adxf_enter();p.word=(u32)D_08B23AC7;p.word=(p.word>>5)<<5;r=adxf_begin_partition_load(a,0,0,b,c,0,0xfffff,d,(void*)p.word,0x800,1);adxf_leave();return r;}
s32 spsd_has_magic(void*p){return libc_memcmp(p,D_0894DE74,4)==0;}
extern void (*D_08AE5A98)(void*,s32,s32);
void adxb_call_ahx_hook(char*p,s32 b,s32 c){void*q=*(void**)(p+0xb8);if(__builtin_expect(!q,1))return;D_08AE5A98(q,b,c);}
