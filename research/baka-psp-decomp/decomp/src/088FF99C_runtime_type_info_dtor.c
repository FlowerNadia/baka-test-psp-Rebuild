typedef struct RefF9 {s32 a,b;struct RefF9 *value;} RefF9;
u8 runtime_type_info_equal(RefF9*a,RefF9*b){u8 r=0;if(a==b || (a->value==b->value && a->value)) r=1;return r;}
u8 runtime_type_info_not_equal(RefF9*a,RefF9*b){u8 r=0;if(a!=b && (a->value!=b->value || !a->value))r=1;return r;}
extern u32 runtime_type_info_vtable;extern void game_heap_free_dispatch(void*);
void runtime_type_info_dtor(void*p,s32 f){if(p){*(void**)p=&runtime_type_info_vtable;if(f&1)game_heap_free_dispatch(p);}}
s32 runtime_type_info_before(RefF9*a,RefF9*b){RefF9*x=a->value,*y=b->value;if(x)a=x;if(y)b=y;return (u32)a<(u32)b;}