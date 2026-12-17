extern void libc_malloc(void),libc_free(void);
typedef void(*Callback)(void);
extern Callback D_08963050[],D_0896305C[];
void gim_set_main_allocators(Callback a,Callback b){if(!a)a=libc_malloc;if(!b)b=libc_free;D_08963050[0]=a;D_0896305C[0]=b;D_08963050[1]=a;D_0896305C[1]=b;}
s32 fpl_pool_allocation_size(void*a,void*b){s32 r=-4;u32 h=(u32)b-8;if(a && *(u32*)a==(u32)a-1){r=-1;if(b){r=-2;if(h>=(u32)a+0x18 && h<(u32)a+((u32*)a)[2]){r=0;if(*(void**)h==a)r=(*(s32*)(h+4)*8)-8;}}}return r;}
extern void gim_texture_clear_resources(void),gim_free_object(s32*);
void gim_texture_release(s32*p){if(p && --*p==0){gim_texture_clear_resources();gim_free_object(p);}}
extern s32 sceKernelLockLwMutex(void*,s32,void*),sceKernelUnlockLwMutex(void*,s32),fpl_arena_free_bytes(void*);
s32 fpl_heap_free_bytes(void*p){s32 r,total,final,*n;void*mutex;void*end;
if(!p || *(u32*)p!=(u32)p+1)r=0x80000100;
else{mutex=(char*)p+0x38;r=sceKernelLockLwMutex(mutex,1,0);if(r>=0){n=*(s32**)((char*)p+0x58);end=(char*)p+0x58;total=0;for(;;){total+=fpl_arena_free_bytes((char*)n+8);if(n==end)break;n=(s32*)*n;}final=total-8;if(final<0)final=0;sceKernelUnlockLwMutex(mutex,1);r=final;}}return r;}