/* identical to allocator_free_nonnull (matched), with its names changed by decompdecomp */
typedef struct {void* (*alloc)(s32); void*(*calloc)(s32,s32);void*other;void(*free)(void*);} Alloc;
extern Alloc game_heap_api;
void allocator_free_nonnull_alt(void*unused,void*p){if(p)game_heap_api.free(p);}
void*allocator_alloc_words(void*unused,s32 n){void*r=0;if(n)r=game_heap_api.calloc(n*4,1);return r;}
extern void game_heap_free_dispatch(void*),byte_deque_free_blocks(void*,s32,s32);
void byte_deque_destroy(s32*p,s32 flags){if(p){if(p[8]){byte_deque_free_blocks(p,p[3],p[7]+4);if(p[8])game_heap_api.free((void*)p[8]);}if(flags&1)game_heap_free_dispatch(p);}}
extern void byte_deque_push_back_grow(void);
typedef struct {s32 pad[4];u8 *cursor;s32 unk;u8 *end;} ByteBuf;
void byte_deque_push_back(ByteBuf*p,u8*src){u8*q=p->cursor;if(q!=p->end-1){u8*dst=q;if(dst){*dst=*src;q=p->cursor;}p->cursor=q+1;}else byte_deque_push_back_grow();}