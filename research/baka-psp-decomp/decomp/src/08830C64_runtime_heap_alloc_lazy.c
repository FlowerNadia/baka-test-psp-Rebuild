/* identical to game_heap_free (matched), with its names changed by decompdecomp */
typedef struct {void(*init)(s32);void(*free)(s32,s32,void*);u32 other[8];} HeapOps;
extern HeapOps game_heap_api;extern u8 game_heap_tracking_initialized;extern s32 game_heap_handle;extern char D_0893BE78[];
s32 create_fpl_heap(const char*,s32,s32,s32);s32 game_get_or_create_heap(void);
void runtime_heap_alloc_lazy(s32 a){if(!game_heap_tracking_initialized){volatile s32 saved=a;game_get_or_create_heap();a=saved;}game_heap_api.free(a,0,(void*)game_heap_api.free);}
