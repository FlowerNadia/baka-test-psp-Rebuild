extern char *D_08B23570[];
extern char D_0894E12C[],D_08B23AC7[];
extern void adx_report_error(char*);
extern s32 adxf_is_open_ready_internal(void*),adxstmf_is_open_or_pending(void*);
extern void adx_service_streams(void),adxf_enter(void),adxf_leave(void);
extern s32 adxf_begin_partition_load(s32,s32,s32,s32,s32,s32,s32,s32,u32,s32,s32);
char *adxf_partition_path_ptr(s32 a){return D_08B23570[a]+16;}
s32 adxf_get_status_internal(s8*p){if(!p){adx_report_error(D_0894E12C);return -3;}return p[1];}
void adxf_wait_for_open(void*p){for(;;){if(adxf_is_open_ready_internal(p)==1)return;if(adxstmf_is_open_or_pending(*(void**)((char*)p+4))==0)return;adx_service_streams();}}
s32 adxf_begin_range_partition(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f){union {u32 v; struct {u32 low:5;u32 high:27;} b;} p;s32 r;adxf_enter();p.v=(u32)D_08B23AC7;p.b.low=0;r=adxf_begin_partition_load(a,0,0,b,c,d,e,f,p.v,0x800,0);adxf_leave();return r;}