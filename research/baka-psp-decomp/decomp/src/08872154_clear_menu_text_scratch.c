typedef struct{u8*cur,*start,*end;u8**node;s32 pad[4];u8**map;} FDeque;
extern void deque_reallocate_map(FDeque*,s32,s32);extern void*(*game_heap_api[])(s32,s32);
void byte_deque_push_front_grow(FDeque*p,u8*q){u8 v=*q;if((u32)((s32)((u8*)p->node-(u8*)p->map)/4)<1U)deque_reallocate_map(p,1,1);p->node[-1]=game_heap_api[1](128,1);{u8**n=p->node-1;u8*b=*n;p->node=n;u8*e=b+128;p->start=b;u8*d=e-1;p->end=e;p->cur=d;if(d)*d=v;}}
extern void anim_counter_load_preset(void*,s32,s32);
extern void memset(void*,s32,s32);
extern u8 extras_menu_state[],savedata_work[];extern u8*asset_shared_scratch;
void extras_reset_carousel_animation(void){u8*p=extras_menu_state;anim_counter_load_preset(p+0x5e8,0,1);*(s16*)(p+0x5fc)=0;*(s16*)(p+0x5fe)=255;p[0x60f]=0;anim_counter_load_preset(p+0x61c,11,1);}
void clear_menu_text_scratch(void){memset(asset_shared_scratch+0x48000,0,0x11000);}
void savedata_reset_utility(void){u8*p=savedata_work;memset(p+0x838,0,4);memset(p+0x10,0,0x828);}