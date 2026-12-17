typedef struct VObj VObj;
typedef struct {void *a[3];void(*destroy)(VObj*);} VT;
struct VObj {VT*vt;};
typedef struct {u8 pad[2];s8 count;u8 p3;void*handles[4];VObj*objs[4];void*more[4];u8 tail[0x14];s32 idx;} Obj;
extern void* pspm_mixer_handle[];
void pspm_enter_critical(void);void pspm_leave_critical(void);void pspm_stop_player(Obj*);void pspm_resampler_destroy(void*);void pspm_release_buffer_slot(void*);void pspmmix_remove_input(void*,void*);void memset(void*,s32,s32);
void pspm_destroy_player(Obj*p){s32 i;if(p){pspm_enter_critical();pspm_stop_player(p);i=0;if(i<p->count){void**table=pspm_mixer_handle;void**base=p->handles;void**slots=(void**)((u8*)p+0xc);loop:;s32 off=i*4;void**q=(void**)(off+(u32)base);i++;if(q[0])pspm_resampler_destroy(q[0]);{void**r=(void**)(off+(u32)slots);pspmmix_remove_input(table[p->idx],r[4]);}if(q[4]){VObj*v=q[4];v->vt->destroy(v);}if(q[8])pspm_release_buffer_slot(q[8]);if(i<p->count)goto loop;}memset(p,0,0x50);pspm_leave_critical();}}