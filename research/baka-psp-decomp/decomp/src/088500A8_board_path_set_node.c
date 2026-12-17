extern s32 D_000186A0;
typedef struct{u8 a,b,c,d,e,f;s16 g;u8 h,pad[3];s32 x,y,z;u8 mode,state;} Obj7;
extern void *memset(void*,s32,u32);
void board_path_reset(Obj7*p){p->a=0;p->b=0;p->c=0;p->d=0;p->e=0;p->f=0;p->g=0;p->h=0;memset(&p->x,0,1024);}
extern s32 board_tile_count(void);
s32 board_path_pick_lowest_estimated_cost(Obj7*p){void*min;s32 result,i,n;Obj7*q;q=p;result=255;i=0;min=&D_000186A0;n=board_tile_count();if(i<n)do{if(q->state==1){s32 sum=q->x+q->y;if(sum<(s32)min){min=(void*)sum;result=i&255;}}i++;q=(Obj7*)((u8*)q+16);}while(i<n);return result;}
extern s32 board_tile_manhattan_distance(u8,u8,u8,u8);
void board_path_set_node(Obj7*p,u8 i,u8 a,u8 b,s32 n){Obj7*q=(Obj7*)((u8*)p+i*16);q->x=n;q->z=0;{u8 c,d;c=p->c;q->mode=a;d=p->d;q->state=b;q->y=board_tile_manhattan_distance(c,d,d,b);}}
extern s32 board_tile_price(s32),board_tile_kind(s32),board_tile_buyout_cost(s32),board_tile_level_total(s32);extern s32 board_tile_ownership_status(void*,s32);
s32 board_tile_cost_per_level(void*p,u8 a){s32 n;if(board_tile_kind(a)==3){if(board_tile_ownership_status((u8*)p+1040,a))goto alternate;n=board_tile_buyout_cost(a);return n/board_tile_level_total(a);}return 0;alternate:n=board_tile_price(a);return n/board_tile_level_total(a);}
