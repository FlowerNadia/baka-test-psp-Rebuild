typedef struct Obj6 Obj6;
typedef struct {void (*a)(void);void(*b)(void);void(*c)(void);void(*destroy)(Obj6*);} VT6;
struct Obj6 {VT6 *vt;};
typedef struct {s8 state,b,c,count;void *p4,*p8,*pc;Obj6 *p10;u8 pad14[4];Obj6 *a[24];Obj6 *b78[2];Obj6 *c80[2];u8 pad88[12];void *p94;u8 pad98[44];} ADX6;
extern void (*adxt_ahx_detach_callback)(void);
extern char D_08949FF0[];
extern void adx_report_error(char*),adxt_Stop(ADX6*),adx_output_destroy(void*),adxsjd_destroy(void*),adxstmf_destroy(void*),adxstmf_set_boundary_callback(void*,s32,s32),lsc_destroy(void*),adxt_peak_destroy(void*),adx_lock_type_1(void),adx_unlock_type_1(void);
extern void *memset(void*,s32,s32);
void adxt_Destroy(ADX6*p){
s32 i;
if(!p){adx_report_error(D_08949FF0);return;}
if(adxt_ahx_detach_callback)adxt_ahx_detach_callback();
if(p->state==1)adxt_Stop(p);
{void *tmp=p->pc;if(__builtin_expect(tmp!=0,0)){p->pc=0;adx_output_destroy(tmp);}}
{void *tmp=p->p4;if(__builtin_expect(tmp!=0,0)){p->p4=0;adxsjd_destroy(tmp);}}
{void *tmp=p->p8;if(__builtin_expect(tmp!=0,0)){p->p8=0;adxstmf_set_boundary_callback(tmp,0,0);adxstmf_destroy(tmp);}}
{void *tmp=p->p94;if(__builtin_expect(tmp!=0,0)){p->p94=0;lsc_destroy(tmp);}}
adx_lock_type_1();
{Obj6 *o=p->p10;if(__builtin_expect(o!=0,0)){p->p10=0;o->vt->destroy(o);}}
i=0;while(i<p->count){
s32 offset=i<<2;u8 *base=(u8*)p+8;u8 *slot=(u8*)(offset+(u32)base);Obj6 *o;
o=*(Obj6**)(slot+16);i++;
if(__builtin_expect(o!=0,0)){*(Obj6**)(slot+16)=0;o->vt->destroy(o);}
o=*(Obj6**)(slot+112);
if(__builtin_expect(o!=0,0)){*(Obj6**)(slot+112)=0;o->vt->destroy(o);}
o=*(Obj6**)((u8*)(offset+(u32)p)+128);
if(__builtin_expect(o!=0,0)){*(Obj6**)((u8*)(offset+(u32)p)+128)=0;o->vt->destroy(o);}
}
{void *tmp=*(void**)((u8*)p+0x74);if(__builtin_expect(tmp!=0,0)){*(void**)((u8*)p+0x74)=0;adxt_peak_destroy(tmp);}}
memset(p,0,196);p->state=0;adx_unlock_type_1();
}