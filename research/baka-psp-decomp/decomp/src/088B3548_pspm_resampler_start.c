typedef struct {s8 a,b;u16 pad;s32 x4,x8,xC,x10,x14,x18,x1C;void *handle;s32 kind;} Stream;
extern s32 rcv_stop(void*);
extern s32 rcv_start(void*);
void pspm_resampler_start(Stream*p){if(p){if(p->b){if(p->kind!=1)rcv_stop(p->handle);p->b=0;}p->x18=0;p->x10=0;p->x1C=0;p->x14=0;if(p->kind!=1)rcv_start(p->handle);p->b=1;}}