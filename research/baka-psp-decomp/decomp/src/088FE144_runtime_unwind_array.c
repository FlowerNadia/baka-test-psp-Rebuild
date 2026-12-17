typedef void(*Dtor)(void*,s32);
typedef struct {char*base;s32 capacity; s32 stride;u32 count;s32 direction;volatile s32 release;Dtor callback;s32 x,y;} Elements;
typedef struct {s32 a,b;Elements*elements;} Obj;
extern void runtime_dispatch_adjusted_deallocation(void*,s32,Dtor,s32,s32,s32);
void runtime_unwind_array(Obj*o){u32 i=0;s32 index=0;char*item=0;Elements*p=o->elements;Dtor cb=0;char*base=0;s32 stride=0;u32 n=0;cb=p->callback;base=p->base;stride=p->stride;n=p->count;
if(p->direction)index=n-1;else{index=p->capacity-n-1;n=index+1;}
if(cb!=0){i=0;item=base+(u32)stride*(u32)index;for(;i<n;i++,item-=stride){cb(item,2);}}
if(*(volatile s32*)((char*)p+20))runtime_dispatch_adjusted_deallocation(base,stride*n,p->callback,p->x,p->y,0);}