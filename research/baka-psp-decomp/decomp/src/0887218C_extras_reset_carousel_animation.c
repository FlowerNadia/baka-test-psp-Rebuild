typedef struct{u8*cur,*start,*end;u8**node;s32 pad[4];u8**map;} FDeque;
extern void deque_reallocate_map(FDeque*,s32,s32);extern void*(*game_heap_api[])(s32,s32);
static inline u8*place(s32 n,u8*p){return p;}
void byte_deque_push_front_grow(FDeque*p,u8*q){u8 v=*q;if((u32)((s32)((u8*)p->node-(u8*)p->map)/4)<1U)deque_reallocate_map(p,1,1);p->node[-1]=game_heap_api[1](128,1);{u8**n=p->node-1;u8*b=*n;p->node=n;u8*e=b+128;p->start=b;u8*d=e-1;p->end=e;p->cur=d;{u8*d2=place(1,d);if(d2)*d2=v;}}}
typedef struct{u8 p[0x5fc];s16 a,b;u8 p600[15];u8 flag;u8 rest[0x38];} State21;
extern State21 extras_menu_state;
extern void anim_counter_load_preset(void*,s32,s32);
void extras_reset_carousel_animation(void){State21*p=&extras_menu_state;anim_counter_load_preset((u8*)p+0x5e8,0,1);p->a=0;p->b=255;p->flag=0;anim_counter_load_preset((u8*)p+0x61c,11,1);}