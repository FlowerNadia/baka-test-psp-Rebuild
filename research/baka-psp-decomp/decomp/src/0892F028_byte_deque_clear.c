typedef struct {s32 a,b,c;u32 *p;} Cursor;
typedef struct {Cursor initial,current;} Container;
typedef void (*FreeFn)(s32);
typedef struct {u32 a,b,c;FreeFn free;} Callbacks;
extern Callbacks game_heap_api;
void byte_deque_clear(void *arg){Container *o=arg;u32 p=(u32)o->initial.p+4;u8 state[4];if(p<(u32)o->current.p){do{s32 v;state[0]=0;v=*(s32*)p;if(v)game_heap_api.free(v);p+=4;}while(p<(u32)o->current.p);}if(o->initial.p!=o->current.p){s32 v=o->current.b;state[1]=0;state[2]=0;if(v)game_heap_api.free(v);}else state[3]=0;o->current=o->initial;}