typedef struct {u8 type,id,pad[42];} Tile;
typedef struct {u8 type,self,pad2,target,pad4,choice,pad6[2];s32 value;Tile tiles[12];} Cmd;
typedef struct {s32 a;u8 b[6];u16 score;u8 kind,padD,flag,padF;s32 e;f32 x,y;s32 f,g,h;} Player;
static inline u8 Tile_GetId(Tile *t) { return t->id; }
extern u8 board_player_table;
extern char D_0893D59C[];
extern Player *items_get_or_default(void*,u8);
extern void board_player_reset(Player*);
extern s32 board_player_has_any_flags(Player*,u8);
extern s32 board_player_get_checkpoint(Player*,u8);
extern u8 board_tile_count(void);
extern s32 board_tile_id(u8);
extern s32 board_tile_kind(u8);
extern s32 board_collect_neighbors(u8,s32,u8*);
extern u8 board_find_most_valuable_property(Player*);
extern s32 board_tile_manhattan_distance(u8,u8);
extern s32 board_cpu_use_landing_search(Player*);
extern u8 board_cpu_pick_costliest_owned_tile_below_cap(Cmd*);
extern s32 board_cpu_status_weight(Cmd*,u8);
extern s32 board_cpu_predicts_card_tile(Cmd*);
extern u8 board_cpu_nth_ranked_opponent(Cmd*,u8);
extern u8 board_cpu_pick_affordable_opponent_tile(Player*);
extern u8 board_cpu_pick_opponent_card_tile(Player*);
extern s32 board_cpu_mean_property_price(void);
extern s32 board_cpu_score_landing(Player*,u8);
extern void libc_printf(char*,u8);
u8 board_cpu_choose_card_target(Cmd *a) {
u8 list[4];
Player p;
s32 zero=0;
s32 i=0;
u8 v=0;
board_player_reset(&p);
switch(a->type) {
case 0: {u8 *table=&board_player_table;
if(board_cpu_use_landing_search(items_get_or_default(table,a->self))) {
if(board_cpu_score_landing(items_get_or_default(table,a->self),a->tiles[0].id)>=a->value+4) {a->target=a->self;return 1;}
}else{
u8 kind;s32 val;
for(i=0;i<board_player_table-1;i++){a->target=board_cpu_nth_ranked_opponent(a,(u8)i);kind=items_get_or_default(table,a->target)->kind;val=board_cpu_status_weight(a,0);if(val<board_cpu_status_weight(a,kind))return 1;}}
return 2;}
case 1: {u8 *table=&board_player_table;
if(board_cpu_use_landing_search(items_get_or_default(table,a->self))) {
if(board_cpu_score_landing(items_get_or_default(table,a->self),a->tiles[1].id)>=a->value+4) {a->target=a->self;return 1;}
}else{
u8 kind;s32 val;
for(i=0;i<board_player_table-1;i++){a->target=board_cpu_nth_ranked_opponent(a,(u8)i);kind=items_get_or_default(table,a->target)->kind;val=board_cpu_status_weight(a,1);if(val<board_cpu_status_weight(a,kind))return 1;}}
return 2;}
case 2: if(board_cpu_score_landing(items_get_or_default(&board_player_table,a->self),a->tiles[2].id)>=a->value+(6)){a->target=a->self;return 1;}return 2;
case 3: if(board_cpu_score_landing(items_get_or_default(&board_player_table,a->self),a->tiles[3].id)>=a->value+(3)){a->target=a->self;return 1;}return 2;
case 4: if(board_cpu_score_landing(items_get_or_default(&board_player_table,a->self),a->tiles[4].id)>=a->value+(-2)){a->target=a->self;return 1;}return 2;
case 5: if(board_cpu_score_landing(items_get_or_default(&board_player_table,a->self),a->tiles[5].id)>=a->value+(-3)){a->target=a->self;return 1;}return 2;
case 6: {if(board_cpu_predicts_card_tile(a))return 1;for(i=0;i<3;i++){u8 id=Tile_GetId(&a->tiles[i]);if(board_cpu_score_landing(items_get_or_default(&board_player_table,a->self),id)<-5)return 1;}if(board_cpu_status_weight(a,items_get_or_default(&board_player_table,a->self)->kind)<0)goto yes6;goto no6;yes6:return 1;no6:return 2;}
case 7: {if(board_cpu_predicts_card_tile(a))return 1;for(i=0;i<3;i++){u8 id=Tile_GetId(&a->tiles[i]);if(board_cpu_score_landing(items_get_or_default(&board_player_table,a->self),id)<-5)return 1;}if(board_cpu_status_weight(a,items_get_or_default(&board_player_table,a->self)->kind)<0)goto yes7;goto no7;yes7:return 1;no7:return 2;}
case 8: {s32 limit=board_cpu_mean_property_price();for(i=0;i<board_player_table-1;i++){u8 kind;s32 val;a->target=board_cpu_nth_ranked_opponent(a,(u8)i);if(items_get_or_default(&board_player_table,a->target)->a>=limit){kind=items_get_or_default(&board_player_table,a->target)->kind;val=board_cpu_status_weight(a,8);if(val<board_cpu_status_weight(a,kind))return 1;}}return 2;}
case 9: {u8 *mgr=&board_player_table;for(i=0;i<board_player_table-1;i++){u8 kind;s32 val;a->target=board_cpu_nth_ranked_opponent(a,(u8)i);if(items_get_or_default(mgr,a->target)->score>zero){kind=items_get_or_default(mgr,a->target)->kind;val=board_cpu_status_weight(a,9);if(val<board_cpu_status_weight(a,kind))return 1;}}return 2;}
case 10:{u8 kind=items_get_or_default(&board_player_table,a->self)->kind;s32 val;a->target=a->self;val=board_cpu_status_weight(a,kind);switch(val<board_cpu_status_weight(a,10)){default:return 1;case 0:return 2;}}
case 11:{for(i=0;i<board_player_table-1;i++){a->target=board_cpu_nth_ranked_opponent(a,(u8)i);p=*items_get_or_default(&board_player_table,a->target);if(!board_player_has_any_flags(&p,2)&&p.kind!=12)return 1;}return 2;}
case 12:{for(i=0;i<board_player_table-1;i++){u8 kind;s32 val;a->target=board_cpu_nth_ranked_opponent(a,(u8)i);p=*items_get_or_default(&board_player_table,a->target);if(items_get_or_default(&board_player_table,a->target)->flag!=255){kind=items_get_or_default(&board_player_table,a->target)->kind;val=board_cpu_status_weight(a,11);if(val<board_cpu_status_weight(a,kind))return 1;}}return 2;}
case 13:switch(board_cpu_use_landing_search(items_get_or_default(&board_player_table,a->self))){default:return 1;case 0:return 2;}
case 18:{v=board_cpu_pick_costliest_owned_tile_below_cap(a);if(v<board_tile_count()){a->choice=v;return 1;}return 2;}
case 19:{v=board_cpu_pick_costliest_owned_tile_below_cap(a);if(v<board_tile_count()){a->choice=v;return 1;}return 2;}
case 20:{v=board_find_most_valuable_property(items_get_or_default(&board_player_table,a->self));if(v<board_tile_count()){a->choice=v;return 1;}return 2;}
case 21:{v=board_find_most_valuable_property(items_get_or_default(&board_player_table,a->self));if(v<board_tile_count()){a->choice=v;return 1;}return 2;}
case 22:{u8 *mgr=&board_player_table;for(i=0;i<board_player_table-1;i++){a->target=board_cpu_nth_ranked_opponent(a,(u8)i);v=board_find_most_valuable_property(items_get_or_default(mgr,a->target));if(v<board_tile_count()){a->choice=v;return 1;}}return 2;}
case 23:{v=board_cpu_pick_affordable_opponent_tile(items_get_or_default(&board_player_table,a->self));if(v<board_tile_count()){a->choice=v;return 1;}return 2;}
case 26:{u8 *mgr=&board_player_table;for(i=0;i<board_player_table-1;i++){u16 v=items_get_or_default(mgr,a->self)->score;a->target=board_cpu_nth_ranked_opponent(a,(u8)i);if(v>=items_get_or_default(mgr,a->target)->score)return 1;}if(board_cpu_predicts_card_tile(a)){a->target=board_cpu_nth_ranked_opponent(a,0);return 1;}return 2;}
case 30:{if(board_cpu_use_landing_search(items_get_or_default(&board_player_table,a->self))){v=board_cpu_pick_opponent_card_tile(items_get_or_default(&board_player_table,a->self));if(v<board_tile_count()){a->choice=v;return 1;}}else{
for(i=0;i<12;i++){s32 n=board_tile_id(Tile_GetId(&a->tiles[i]));s32 t=board_tile_kind(Tile_GetId(&a->tiles[i]));libc_printf(D_0893D59C,Tile_GetId(&a->tiles[i]));if(t==1&&!board_player_get_checkpoint(items_get_or_default(&board_player_table,a->self),(u8)(n-1))){if(i<5)return 2;
{ s32 best=255;s32 count,j;a->choice=255;count=board_collect_neighbors(Tile_GetId(&a->tiles[i]),255,list);if(count>0){for(j=0;j<count;j++){if(board_tile_kind(list[j])==3&&board_tile_manhattan_distance(items_get_or_default(&board_player_table,a->self)->b[1],Tile_GetId(&a->tiles[i]))<best){best=board_tile_manhattan_distance(items_get_or_default(&board_player_table,a->self)->b[1],Tile_GetId(&a->tiles[i]));a->choice=list[j];}}}if(a->choice!=255)return 1;}
}}}return 2;}
case 32:{for(i=0;i<12;i++){s32 n=board_tile_id(Tile_GetId(&a->tiles[i]));if(board_tile_kind(Tile_GetId(&a->tiles[i]))==1&&!board_player_get_checkpoint(items_get_or_default(&board_player_table,a->self),(u8)(n-1))){if(i<5)return 2;a->choice=Tile_GetId(&a->tiles[i]);return 1;}}return 2;}
default:return 2;
}
}