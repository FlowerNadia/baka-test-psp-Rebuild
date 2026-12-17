typedef struct{u32 x;void*h;u32 x8;s32 size;s32 pos;s32 pad[6];s32 v2c;s32 v30;}File;
extern void adxstmf_open_range_async(void*,void*,s32,s32,s64);
extern void adxstmf_open_range_sync(void*,void*,s32,s32,s64);
extern s32 adxstmf_get_state(void*);
extern void adxstmf_close_sync(void*);
extern void adx_report_error(char*);
extern s32 adxf_get_size_sectors_internal(File*);
extern char D_0894E210[],D_0894E1D4[];
s32 adxf_bind_range_async(File*p,void*b,s32 c,s32 d,s32 e){p->v2c=d;p->v30=c;p->size=e;p->pos=0;adxstmf_open_range_async(p->h,b,c,d,(s64)e*2048);return 0;}
s32 adxf_bind_range_sync(File*p,void*b,s32 c,s32 d,s32 e){s32 r=0;p->v2c=d;p->v30=c;p->size=e;p->pos=0;adxstmf_open_range_sync(p->h,b,c,d,(s64)e*2048);if(adxstmf_get_state(p->h)==4){adxstmf_close_sync(p->h);r=-1;}return r;}
s32 adxf_bind_path_async(File*p,void*b,s32 c){if(!b){adx_report_error(D_0894E210);return -1;}p->v30=c;p->size=0xFFFFF;p->pos=0;adxstmf_open_range_async(p->h,b,c,0,0x7FFFF800LL);return 0;}
s32 adxf_bind_path_sync(File*p,void*b,s32 c){if(!b){adx_report_error(D_0894E1D4);return -1;}p->v30=c;p->size=0xFFFFF;p->pos=0;adxstmf_open_range_sync(p->h,b,c,0,0x7FFFF800LL);if(adxstmf_get_state(p->h)==4){adxstmf_close_sync(p->h);return -1;}if(p->size==0xFFFFF)p->size=adxf_get_size_sectors_internal(p);return 0;}