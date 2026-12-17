/* identical to board_path_destroy (matched), with its names changed by decompdecomp */
extern u32 board_path_vtable;
extern void game_heap_free_dispatch(void*);
void board_scored_path_destroy(void*p,s32 f){if(p){*(void**)((char*)p+0x40C)=&board_path_vtable;if(f&1)game_heap_free_dispatch(p);}}
typedef struct {s32 x,y,z;} Vec3;
void copy_three_words_to_1c(void*a,Vec3*b){*(Vec3*)((char*)a+0x1C)=*b;}
extern void board_cpu_route_plan_reset(s32);
extern void board_player_reset(void*);
extern void runtime_construct_array_without_cleanup(s32,s32,s32,void*);
extern s32 board_route_chain_construct;
s32 board_cpu_route_plan_construct(s32 a){runtime_construct_array_without_cleanup(a+0x80,0x18,0x1564,&board_route_chain_construct);board_player_reset((void*)(a+0x202A0));board_cpu_route_plan_reset(a);return a;}
extern void byte_deque_push_front_grow(void*,u8*);
void byte_deque_push_front(u8**a,u8*b){u8*p=a[0]-1;if(a[0]!=a[1]){if(p)*p=*b;a[0]--;return;}byte_deque_push_front_grow(a,b);}