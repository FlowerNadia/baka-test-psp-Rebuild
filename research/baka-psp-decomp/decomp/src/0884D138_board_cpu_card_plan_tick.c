typedef struct {u8 id,index,pad[2],state,unknown,cursor,count;s32 value;u8 records[1][44];} Work;
typedef struct {u8 pad[12];u8 type;} Item;
extern u8 board_player_table[];
extern Item *items_get_or_default(void*,s32);
extern s32 board_cpu_choose_card_target(Work*);
extern s32 board_cpu_mean_predicted_score(Work*);
extern s32 board_cpu_prediction_tick(void*);
s32 board_cpu_card_plan_tick(Work*p){
u8 type=items_get_or_default(board_player_table,p->index)->type;
switch(p->state){
case 0:
if(p->id!=255){if(type==12 || type==11)return 2;p->state=1;}
else return 2;
break;
case 1:
if(p->cursor<p->count){
if(board_cpu_prediction_tick(p->records[p->cursor])!=255)p->cursor++;
}else{p->cursor=0;p->value=board_cpu_mean_predicted_score(p);p->state=2;}
break;
case 2:return board_cpu_choose_card_target(p);
}
return 0;
}