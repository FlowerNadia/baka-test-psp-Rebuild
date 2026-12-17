typedef struct {s8 state,a,b,c;u8 id,group,kind,dir;} Obj;
extern s32 board_player_table;
extern Obj*items_get_or_default(void*,s32);
extern s32 board_collect_neighbors(u8,u8,void*);
extern s32 board_find_neighbor_slot(u8,u8);
extern s32 board_neighbor_at(u8,s32);
extern s32 board_direction_between_tiles(u8,s32);
u8 board_direction_from_delta(s16 a,s16 b){u8 r;if(a>0)return b>0;r=2;if(b<=0)r=3;return r;}
void board_pick_neighbor_slot(u8 a,u8 b){u8 buf[4];Obj*p=items_get_or_default(&board_player_table,a);if(!board_collect_neighbors(p->group,p->kind,buf))board_collect_neighbors(p->group,255,buf);{s32 v=board_find_neighbor_slot(p->group,buf[b]);v=board_neighbor_at(p->group,v);v=board_direction_between_tiles(p->group,v);p->dir=v&255;}}
u8 board_neighbor_slot_for_direction(u8 a,u8 b){s32 i=0;u8 j;for(;i<4;i++){s32 v;j=i;v=board_neighbor_at(a,j);if(v>=64)break;if(board_direction_between_tiles(a,v)==b)return j;}return 255;}
void board_begin_route_choice(Obj*p,u8 a){p->state=1;p->id=a;p->group=items_get_or_default(&board_player_table,a)->group;p->kind=items_get_or_default(&board_player_table,a)->kind;}