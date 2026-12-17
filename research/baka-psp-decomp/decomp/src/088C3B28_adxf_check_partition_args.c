extern char D_0894DF28[],D_0894DF8C[],D_08B23AC7[];
extern void adx_report_error(char*);
extern void adxf_enter(void),adxf_leave(void);
extern s32 adxf_begin_partition_load(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
typedef struct {s8 a,b;u16 serial;s32 c,d,e;} Rec;
extern Rec D_08B23970[];extern u16 D_08B23A70[];extern s32 D_08B23A90;
void adxf_spin_delay(void){s32 i=50000;do{i-=25;}while(i!=0);}
s32 adxf_check_partition_args(u32 a,void*b){if(a>=256){adx_report_error(D_0894DF28);return -3;}if(!b){adx_report_error(D_0894DF8C);return -3;}return 0;}
void adxf_record_trace(s32 a,s32 b,s32 c,s32 d,s32 e){union {u32 v;struct{u32 low:4;u32 hi:28;}b;}q;s32 v=D_08B23A90;q.v=v+((u32)(v>>31)>>28);q.b.low=0;s32 n=v-q.v;Rec*p=&D_08B23970[n];D_08B23A90=n;if(b==0)D_08B23A70[a]++;p->e=e;D_08B23A90=n+1;p->a=a;p->b=b;p->c=c;p->d=d;p->serial=D_08B23A70[a];}
s32 adxf_begin_path_partition(s32 a,s32 b,s32 c,s32 d){s32 r;union {u32 v;struct{u32 low:5;u32 hi:27;}b;}q;adxf_enter();q.v=(u32)D_08B23AC7;q.b.low=0;r=adxf_begin_partition_load(a,0,0,b,c,0,0xfffff,d,q.v,0x800,0);adxf_leave();return r;}