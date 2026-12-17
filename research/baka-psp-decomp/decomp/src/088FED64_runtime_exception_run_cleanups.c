typedef struct CleanupEntry { void (*fn)(); u16 index,next; u8 flags,pad[3]; } CleanupEntry;
typedef struct CleanupInfo {u16 index,pad; s32 arg4,arg8;} CleanupInfo;
typedef struct CleanupContext {u8 pad[8]; CleanupEntry *entries; void **objects; CleanupInfo *info;} CleanupContext;
extern void runtime_destroy_array(void*,s32,s32,void(*)(),s32,s32);
void runtime_exception_run_cleanups(CleanupContext *ctx,u16 first,u16 end){
u16 i;void **objects=ctx->objects;
CleanupEntry *e;
for(i=first;i!=end;i=e->next){
CleanupInfo *info=0;
s32 flags;
s32 indirect;
void *object;
e=&ctx->entries[i];
flags=e->flags;

if((flags&2)&&!*(s32*)objects[*(u16*)((u8*)e+16)])continue;
indirect=flags&8;
if(indirect){info=&ctx->info[e->index];object=objects[info->index];}
else object=objects[e->index];
if(flags&1)object=*(void**)object;
if(flags&128)*(s32*)object=0;
else if(!(flags&4)){
 void(*fn)()=e->fn;
 if(indirect){void (*fn3)() = fn; runtime_destroy_array(object,info->arg8,info->arg4,fn3,0,0);}
 else fn(object,(flags&64)?0:2);
}
else if(object){
 void(*fn)()=e->fn;
 if(indirect){void (*fn2)(void *, s32) = (void (*)(void *, s32))fn; fn2(object, info->arg4);}
 else fn(object);
}
}
}
