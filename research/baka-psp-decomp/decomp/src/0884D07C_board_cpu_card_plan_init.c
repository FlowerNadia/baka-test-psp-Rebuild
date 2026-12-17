extern s32 board_tile_id(u8);
extern void board_cpu_prediction_reset(void*),board_cpu_prediction_init(void*,void*,s32);
extern void *items_get_or_default(void*,u8);
extern u8 board_cpu_card_prediction_counts[],board_player_table[];
extern void board_cpu_card_plan_reset(void*);
void board_cpu_card_plan_init(void*arg,u8 a){s32 i;void*q;board_cpu_card_plan_reset(arg);((u8*)arg)[1]=a;((u8*)arg)[0]=((u8*)items_get_or_default(board_player_table,((u8*)arg)[1]))[14];((u8*)arg)[7]=board_cpu_card_prediction_counts[((u8*)arg)[0]];i=0;q=(u8*)arg+12;if(i<((u8*)arg)[7]){do{void*r=items_get_or_default(board_player_table,((u8*)arg)[1]);i++;board_cpu_prediction_init(q,r,i&255);q=(u8*)q+44;}while(i<((u8*)arg)[7]);}}
