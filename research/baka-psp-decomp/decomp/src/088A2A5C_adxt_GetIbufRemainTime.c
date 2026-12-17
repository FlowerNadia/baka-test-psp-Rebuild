typedef struct ADXBuf ADXBuf;
typedef struct {void *a[9]; s32 (*get)(ADXBuf*,s32);} ADXV;
struct ADXBuf {ADXV *vt;};
typedef struct {s8 pad; s8 state; s16 pad2; s32 handle; u8 pad8[12]; ADXBuf *buf;} ADXT;
void adx_enter_noop(void); void adx_leave_noop(void); void adx_report_error(char*);
s32 adxsjd_get_sample_rate(s32); s32 adxsjd_get_channel_count(s32);
extern char D_0894A114[], D_0894A140[], D_0894A394[];
extern f32 D_08956FB0;
f32 adxt_GetIbufRemainTime(ADXT *p) {
 struct {f32 a,b; volatile f32 f; f32 t;} q; s32 c,n,rate; ADXBuf *b;
 adx_enter_noop(); q.t=0.f;
 if(!p){adx_report_error(D_0894A394);q.b=D_08956FB0;goto out;}
 if(p->state<2)goto done;
 b=p->buf;if(__builtin_expect(b!=0,0)) goto process; goto done;
 process:
 c=b->vt->get(b,1);
 if(p->state>=2)n=adxsjd_get_channel_count(p->handle);else n=0;
 if(!p){adx_report_error(D_0894A114);rate=-1;}else{if(p->state>=2)rate=adxsjd_get_sample_rate(p->handle);else rate=0;}
 q.f=(f32)rate;q.t=(f32)((c/(n*18))<<5)/q.f;
 done:q.b=q.t;
 out:q.a=q.b;adx_leave_noop();return q.a;
}