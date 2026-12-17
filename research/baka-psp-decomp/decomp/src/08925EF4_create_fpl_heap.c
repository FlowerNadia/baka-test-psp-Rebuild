typedef struct Heap {u32 mark;s32 uid;u32 flags;char name[32];u32 size,zero,one;u8 mutex[32];struct Heap *next,*prev;u8 data[1];} Heap;
extern s32 sceKernelCreateFpl(const char*,s32,s32,u32,s32,void*);
extern s32 sceKernelTryAllocateFpl(s32,void*),sceKernelCreateLwMutex(void*,const char*,s32,s32,void*),sceKernelCpuSuspendIntr(void);
extern void sceKernelDeleteFpl(s32),sceKernelCpuResumeIntr(s32),fpl_arena_init(void*,s32);
extern s32 fpl_heap_count;
Heap *create_fpl_heap(char *name,u32 size,u32 flags){
Heap*p,*block;s32 uid,i,token;u32 attr=0x4000;
size+=255;size=__builtin_allegrex_ins(size,0,0,8);
if(flags&0x4000)uid=sceKernelCreateFpl(name,2,0x4000,size,1,0);else uid=sceKernelCreateFpl(name,2,0,size,1,0);
if(uid<0)return 0;
if(sceKernelTryAllocateFpl(uid,&block)<0)goto fail;
p=block;{union{u32 w;struct{u32 low:14;u32 flag:1;u32 hi:17;}b;} f;u32 base=(flags&1)?size:0;f.w=flags;p->flags=base|__builtin_allegrex_ext(flags,14,1);}p->uid=uid;
for(i=0; (name[i]!=0)&(i<31); i++)p->name[i]=name[i];
p->name[i]=0;p->one=1;p->size=size;p->zero=0;
if(sceKernelCreateLwMutex(p->mutex,name,0x200,0,0)<0)goto fail;
{struct Node {struct Node *next,*prev;};volatile struct Node *node=(struct Node*)&p->next;node->prev=node;node->next=node;}
fpl_arena_init(p->data,size-0x60);
token=sceKernelCpuSuspendIntr();p->mark=(u32)p+1;fpl_heap_count++;sceKernelCpuResumeIntr(token);return p;
fail:sceKernelDeleteFpl(uid);return 0;
}
