/* identical to window_slot_bind_and_draw (matched), with its names changed by decompdecomp */
extern s32 window_pool_base,window_slots[32];
extern s32 (*game_heap_api[])(s32,s32);
extern void memset(s32,s32,s32);
extern void window_begin_open(s32,s16,s16);
extern s32 window_init_nine_slice(s32,s16,s16,s32,s32,s32,s32,u8,u8,s32);
extern void window_set_uv_bank(s32,s32),window_step_and_draw(s32,s32);
void window_slot_begin_open(u8 a,s16 b,s16 c){s32 p=window_slots[a];if(p && a<32)window_begin_open(p,b,c);}
void window_slot_create(u8 a,s16 b,s16 c,s32 d,s32 e,s32 f,s32 g,u8 h,u8 i,s32 j){if(a<32)window_slots[a]=window_init_nine_slice(window_pool_base+(a<<8),b,c,d,e,f,g,h,i,j);}
void window_slot_step_and_draw(u8 a,s32 b,s32 c){s32 *p=&window_slots[a];if(*p && a<32){if(c<8)window_set_uv_bank(*p,c);window_step_and_draw(*p,b);}}
void window_pool_init(void){s32 i;window_pool_base=game_heap_api[1](0x2000,0);memset(window_pool_base,0,0x2000);for(i=0;i<32;i++)window_slots[i]=0;}