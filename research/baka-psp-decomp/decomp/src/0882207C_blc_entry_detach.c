typedef struct{void*ptr;u16 id;s16 refs;s32 a,b,c,d;} Resource;
typedef struct{u16 id;u8 data[14];} Slot;
typedef struct{Resource res[9];Slot slots[12];u8 tail[11];u8 flag;} Root;
extern Root blc_cache;extern struct{void*pad[3];void(*free)(void*);}game_heap_api;extern void memset(void*,s32,s32);
void blc_entry_detach(s32 arg){s32 i=arg&65535;if(i<12){s32 offset=i*16;Root*root=&blc_cache;Root*shift=(Root*)(offset+(u32)root);u16 idx=shift->slots[0].id;if(idx!=65535){Resource*r=(Resource*)(idx*24+(u32)root);s32 n=r->refs-1;r->refs=n;if((s16)n<=0){if(!root->flag){if(r->ptr){game_heap_api.free(r->ptr);r->ptr=0;}}r->id=65535;r->refs=0;r->a=0;r->b=0;r->c=0;}memset((void*)(offset+(u32)&root->slots),0,16);shift->slots[0].id=65535;}}}