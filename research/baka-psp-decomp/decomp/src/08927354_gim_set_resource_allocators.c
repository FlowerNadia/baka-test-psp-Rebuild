typedef void(*Callback)(void);void libc_malloc(void),libc_free(void),gim_cache_alloc_disabled(void),gim_cache_free_disabled(void);
extern Callback D_08963054,D_08963060,D_08963058,D_08963064;
void gim_set_resource_allocators(Callback a,Callback b){if(!a)a=libc_malloc;if(!b)b=libc_free;D_08963054=a;D_08963060=b;}
void gim_set_cache_allocators(Callback a,Callback b){if(!a)a=gim_cache_alloc_disabled;if(!b)b=gim_cache_free_disabled;D_08963058=a;D_08963064=b;}
s32 fpl_arena_free_bytes(s32*p){return ((((u32)(p[2]-24)>>3)-p[3])*8)-8;}
s32 fpl_arena_is_empty(s32*p){s32 r=0;if(p){if(p[0]==(s32)((u8*)p-1))r=p[3]==0;}return r;}
