typedef struct {s8 a,state;u8 pad2[2];s32 handle;u8 pad8[16];u8*buffer;s32 blocks;u8 pad20[4];s32 flag;} ReadObj;
void cri_loader_cancel(s32);void cri_loader_get_status(s32,s32*);void cri_loader_get_result_size_i64(s32,s64*);void cri_zero_memory(void*,s32);
void crifs_poll_sector_read(ReadObj*p){s32 status;s64 size;s32 blocks,rem;
if(p->state==2){
if(p->flag==1)cri_loader_cancel(p->handle);
cri_loader_get_status(p->handle,&status);
if(status==2)goto ready;
{s32 t=status;if(t!=0)goto nonzero;p->state=1;goto zero;
nonzero:if(t!=3)return;p->state=t;
zero:p->blocks=0;return;}
ready:{cri_loader_get_result_size_i64(p->handle,&size);blocks=size/2048;rem=size%2048;
if(rem>0){u8 *dst=p->buffer;dst+=(blocks<<11)+rem;cri_zero_memory(dst,2048-rem);blocks++;}
p->blocks=blocks;p->state=1;
}
}}
