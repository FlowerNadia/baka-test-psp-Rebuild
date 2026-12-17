extern void adxf_enter(void),adxf_leave(void),adx_report_error(char *),adxf_wait_for_open(void *);
extern s32 adxstmf_path_exists(void *),adxstmf_is_read_busy(void *);
extern s64 adxstmf_get_size_bytes64(void *);
extern char D_0894E418[],D_0894E358[];
typedef struct {s32 a;void *p;} Obj;
s32 ahx_get_channel_pan(s8 *p,s32 a){s32 r=0;if(p[0x1A9]){if(*(s32*)(p+0x1EC)==2){if(a==1){r=15;if(p[0x21A]>0)r=p[0x21B]>>3;}else{r=-15;if(p[0x20E]>0)r=p[0x20F]>>3;}}else if(p[0x20E]>0)r=p[0x20F]>>3;}return r;}
s32 adxf_path_exists(void *p){s32 r=0;adxf_enter();if(!p)adx_report_error(D_0894E418);else r=adxstmf_path_exists(p);adxf_leave();return r;}
s32 adxf_get_stream_substate(Obj *p){s32 r=0;adxf_enter();if(p && p->p)r=adxstmf_is_read_busy(p->p);adxf_leave();return r;}
s64 adxf_get_size_bytes64(Obj *p){s64 r=-3;adxf_enter();if(p){s64 v;adxf_wait_for_open(p);r=-1;v=adxstmf_get_size_bytes64(p->p);if(v<=0x7FFFF7FFLL)r=v;}else adx_report_error(D_0894E358);adxf_leave();return r;}