typedef struct Obj1 Obj1;
typedef struct V1 { void (*a)(void); void (*b)(void); void (*c)(void); void (*destroy)(Obj1*); } V1;
struct Obj1 { Obj1 *vt; };
typedef struct C1 { s8 active; u8 pad1[2]; s8 count; u8 pad4[4]; void *p8; void *pc; s32 p10; u8 pad14[124]; Obj1 *slots[130]; } C1;
extern char D_0894E854[];
extern void aixp_stop_impl(C1*); extern void aixp_destroy_track_handles(C1*); extern void aixp_lock(void); extern void aixp_unlock(void); extern void aixp_report_error(char*);
extern void adxstmf_set_boundary_callback(void*,s32,s32); extern void adxstmf_destroy(void*); extern void aix_demux_destroy(void*); extern void memset(void*,s32,s32);
void aixp_destroy_impl(C1 *p) {
s32 i; void *v; Obj1 *o; C1 *q;
if(__builtin_expect(!p,0)){aixp_report_error(D_0894E854);return;}
aixp_stop_impl(p);
v=p->pc; if(__builtin_expect(!!v,0)){p->pc=0;adxstmf_set_boundary_callback(v,0,0);adxstmf_destroy(v);}
if(__builtin_expect(!!p->p10,0))aixp_destroy_track_handles(p);
aixp_lock();
i=0; if(p->count>0){q=(C1*)((u8*)p+8); do {o=q->slots[0];if(__builtin_expect(!!o,0)){q->slots[0]=0;((void (**)(Obj1*))o->vt)[3](o);} i++; q=(C1*)((u8*)q+4); }while(i<p->count);}
o=p->slots[0];if(__builtin_expect(!!o,0)){p->slots[0]=0;((void (**)(Obj1*))o->vt)[3](o);}
{void *v2=p->p8;if(__builtin_expect(!!v2,0)){p->p8=0;aix_demux_destroy(v2);}}
memset(p,0,0x298);p->active=0;aixp_unlock();
}