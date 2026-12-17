typedef struct {void(*init)(s32);void(*free)(s32,s32);u32 other[8];} HeapOps;
extern HeapOps game_heap_api;extern u8 game_heap_tracking_initialized;extern s32 game_heap_handle;extern char D_0893BE78[];
s32 create_fpl_heap(const char*,s32,s32,s32);s32 game_get_or_create_heap(void);
void game_heap_free(s32 a){if(!game_heap_tracking_initialized)game_get_or_create_heap();game_heap_api.free(a,0);}
s32 game_get_or_create_heap(void){if(!game_heap_handle){s32 t=create_fpl_heap(D_0893BE78,0x1100000,0,0);game_heap_handle=t;game_heap_api.init(t);}return game_heap_handle;}
void quad_set_normalized_uv(s32,s32,s32,s32,s32,s32,s32);void quad_set_centered_x_and_y(s32,s32,s32,f32);
void quad_setup_uv_and_width(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g){s32 x=d&65535,y=e&65535;quad_set_normalized_uv(a,b&65535,c&65535,x,y,f&65535,g&65535);quad_set_centered_x_and_y(a,x,y,0.0f);}
typedef struct {s32 a,b,c,d;} Rec;extern Rec game_heap_tracker[];
void game_heap_reset_slot(s32 a){s32 i=a&255;if(i<128){Rec*p=&game_heap_tracker[i];p->a=0;p->b=1;p->c=0;}}
