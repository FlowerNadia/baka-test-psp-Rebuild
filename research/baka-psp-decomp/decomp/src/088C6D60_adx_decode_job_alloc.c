typedef struct Slot6D { s32 active,id,a,b; u8 pad[24]; s32 x,y; s16 p,q; u8 tail[8]; } Slot6D;
extern Slot6D adx_decode_jobs[16];
void *memset(void *,s32,u32);
void adx_compute_predictor_coefficients(s32,s32,void*,void*);
void *adx_decode_job_alloc(void) {
s32 i; Slot6D *base=adx_decode_jobs, *scan=base, *p, *r;
i=0;
do {
if(!(scan++)->active) break; i++;
if(!(scan++)->active) break; i++;
if(!(scan++)->active) break; i++;
if(!(scan++)->active) break; i++;
if(!(scan++)->active) break; i++;
if(!(scan++)->active) break; i++;
if(!(scan++)->active) break; i++;
if(!(scan++)->active) break; i++;
} while(i<16);
r=0; if(i!=16) {
p=(Slot6D *)((i*60)+(u32)base);
memset(p,0,60);
p->active=1;p->id=i;p->a=0;p->b=0;
adx_compute_predictor_coefficients(500,44100,&p->p,&p->q);
p->x=0;r=p;p->y=0;
} return r;
}