extern s32 board_tile_id(u8);
extern void board_cpu_prediction_reset(void*),board_cpu_prediction_init(void*,void*,s32);
extern void *items_get_or_default(void*,u8);
extern u8 board_cpu_card_prediction_counts[],board_player_table[];
s32 board_cpu_status_weight(s32 a,s32 b){u32 n=(u8)b;switch(n){case 0:case 1:return -1;case 2:case 3:case 4:case 5:return 1;case 6:case 7:return 2;case 8:case 9:return -2;case 10:return 1;case 11:return -2;case 12:return -4;default:return 0;}}
s32 board_cpu_predicts_card_tile(void*p){s32 i=0;u8*q=(u8*)p+12;do{if(board_tile_id(q[1])==5)return 1;i++;q+=44;}while(i<6);return 0;}
void board_cpu_card_plan_reset(void*p){u8*q;s32 i;((u8*)p)[0]=255;((u8*)p)[1]=255;((u8*)p)[2]=0;((u8*)p)[3]=255;((u8*)p)[4]=0;((u8*)p)[5]=255;((u8*)p)[6]=0;i=0;q=(u8*)p+12;do{board_cpu_prediction_reset(q);i++;q+=44;}while(i<12);}
void board_cpu_card_plan_init(void*arg,s32 a){u8*p=arg;u8*q;s32 i;board_cpu_card_plan_reset(p);p[1]=(u8)a;p[0]=((u8*)items_get_or_default(board_player_table,p[1]))[14];p[7]=board_cpu_card_prediction_counts[p[0]];i=0;q=p+12;if(p[7]>0){do{void*r=items_get_or_default(board_player_table,p[1]);i++;board_cpu_prediction_init(q,r,i&255);q+=44;}while(i<p[7]);}}
