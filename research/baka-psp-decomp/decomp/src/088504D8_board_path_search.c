typedef struct ObjLoop27 ObjLoop27;
typedef struct {s16 delta,pad;s32 (*call)(void*);} Method27;
typedef struct {u8 p[16];Method27 next;} Vtable27;
struct ObjLoop27 {u8 state,active,index;u8 p[0x409];Vtable27 *vtable;};
s32 board_path_expand_node(ObjLoop27*,s32);s32 board_tile_count(void);
u8 board_path_search(ObjLoop27*p){s32 i;if(!p->active)return 1;i=p->index;while(!board_path_expand_node(p,i)){Method27*m=&p->vtable->next;i=m->call((u8*)p+m->delta);if(i==255||i>=board_tile_count())return 0;}return 1;}