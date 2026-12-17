typedef struct Adxf {s8 active,state,flag2,flag3;void *stream;s32 f8,fc,f10,f14,f18,f1c,f20,f24,f28,f2c,f30;} Adxf;
typedef struct {u8 active,phase;u16 serial;s32 a,b;s32 result;} AdxfLog;
typedef struct{u16 a,serial;u8 pad[28];} AdxfInfo;
extern Adxf D_08B23230[16];extern AdxfLog D_08B23970[16];extern AdxfInfo D_08B23A70;extern s32 D_08B23A90;
extern char D_0894E044[],D_0894E078[];
void *adxstmf_create(s32,s32);
void adxstmf_open_range_async(void*,s32,s32,s32,s64);
void adx_report_error(char*);
static inline void trace_adx(s32 a, s32 b, s32 phase) {
    s32 i = D_08B23A90 % 16;
    AdxfLog *log = &D_08B23970[i];
    if (!phase) D_08B23A70.serial++;
    log->active = 1;
    log->serial = D_08B23A70.serial;
    log->phase = phase;
    log->a = a;
    log->b = b;
    log->result = -1;
    D_08B23A90 = i + 1;
}
Adxf *adxf_open_range_async_internal(s32 arg0,s32 arg1,s32 arg2,s32 arg3) {
    Adxf *h = 0, *result;
    char *error;
    s32 i;
    trace_adx(arg0,arg1,0);
    for (i = 0; i < 16; i++) {
        Adxf *p = &D_08B23230[i];
        if (p->active == 0) {
            h = p;
            break;
        }
    }
    error=D_0894E044;
if(h){void *stream=adxstmf_create(0,256);h->stream=stream;
if(stream){h->f28=512;h->state=1;h->active=1;h->f14=0;h->f18=0;h->f1c=0;h->flag2=0;h->f8=0;h->flag3=0;h->f2c=arg2;h->f30=arg1;h->f10=0;result=h;h->fc=arg3;
adxstmf_open_range_async(h->stream,arg0,arg1,arg2,(s64)arg3*2048);}
else {error=D_0894E078;goto fail;}
}else{
fail:result=0;adx_report_error(error);
}
trace_adx(arg0,arg1,1);
return result;
}
