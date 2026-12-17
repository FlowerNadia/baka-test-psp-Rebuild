static inline u32 pagesize8(void){return 4096;}
typedef struct {u32 prev,size;} Block8;
typedef struct {u32 a,b;Block8 *top;} Heap8;
extern Heap8 D_0895C720;
extern u8 *D_0895CB30;
extern s32 D_0895CB3C;
extern void runtime_heap_lock(s32);
extern void runtime_heap_unlock(s32);
extern u8 *libc_sbrk_reentrant(s32,s32);
s32 runtime_heap_trim(s32 arena,s32 pad){
 s32 size,extra,diff;u32 page=pagesize8(); u8 *end;
 runtime_heap_lock(arena);
 size=D_0895C720.top->size&~3;
 extra=(((u32)(size-pad+page-17)/page)-1)*page;
 if(extra>=4096){
 if(libc_sbrk_reentrant(arena,0)==(u8*)D_0895C720.top+size){
 if(libc_sbrk_reentrant(arena,-extra)==(u8*)-1){
 end=libc_sbrk_reentrant(arena,0);
 diff=end-(u8*)D_0895C720.top;
 if(diff>=16)goto update8;
 goto failed8;
 }

 D_0895C720.top->size=(size-extra)|1;
 D_0895CB3C-=extra;
 runtime_heap_unlock(arena);return 1;
 }
 runtime_heap_unlock(arena);return 0;
 }
 runtime_heap_unlock(arena);return 0;
update8:
 D_0895CB3C=end-D_0895CB30;
 D_0895C720.top->size=diff|1;
failed8:
 runtime_heap_unlock(arena);return 0;
}