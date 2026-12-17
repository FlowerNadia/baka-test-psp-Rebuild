/* identical to input_map_destroy (matched), with its names changed by decompdecomp */
extern u32 input_map_vtable;
extern void game_heap_free_dispatch(void*);
extern void input_map_init(void*);
void input_map_destroy_alt2(void *p,s32 f){if(p){*(void**)((char*)p+0x54)=&input_map_vtable;if(f&1)game_heap_free_dispatch(p);}}
void input_map_member_56c_destroy(void *p,s32 f){if(p){if((char*)p+0x56C)*(void**)((char*)p+0x5C0)=&input_map_vtable;if(f&1)game_heap_free_dispatch(p);}}
void *input_map_pair_construct(void *p){input_map_init(p);input_map_init((char*)p+0x58);return p;}
void input_map_pair_destroy(void *p,s32 f){if(p){if((char*)p+0x58)*(void**)((char*)p+0xAC)=&input_map_vtable;*(void**)((char*)p+0x54)=&input_map_vtable;if(f&1)game_heap_free_dispatch(p);}}