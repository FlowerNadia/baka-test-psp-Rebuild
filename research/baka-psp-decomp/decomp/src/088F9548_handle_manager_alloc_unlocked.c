typedef struct {s32 size,count,used,peak;u8 *data;s8 *flags;} Pool;
extern void cri_memset(void*,s32,s32);
void *handle_manager_alloc_unlocked(Pool *p,s32 *out) {
s32 i; u8 *result;
i=0;{s32 n=p->count;if(n>0){s8*flags=p->flags;s32 r=n&3;if(__builtin_expect(n>=2,0))goto rem;
first:if(flags[i]==0)goto found;i++;if(i>=n)goto done;
loop:if(flags[i]==0)goto found;i++;if(flags[i]==0)goto found;i++;if(flags[i]==0)goto found;i++;if(flags[i]==0)goto found;i++;if(i<n)goto loop;goto done;
rem:{if(r==0)goto loop;if(r<2)goto first;if(r<3)goto second;if(flags[i]==0)goto found;i++;second:if(flags[i]==0)goto found;i++;goto first;}
found:flags[i]=1;}done:;}
if(i==p->count)return 0;
result=p->data+i*p->size;
cri_memset(result,0,p->size);
p->used++;
if(p->peak<p->used)p->peak=p->used;
if(out)*out=p->size;
return result;
}
