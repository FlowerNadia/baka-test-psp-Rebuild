extern u8 exam_subject_categories[],exam_subject_ratings[],board_player_table[];
extern void exam_reset_state(void*);
extern u8 *items_get_or_default(void*,u8);
extern s32 board_exam_tick(s32);
extern s32 (*pad_api[])(s32);
u8 exam_subject_category(u8 a){if(a<23)return exam_subject_categories[a];return 0;}
u8 exam_get_subject_rating(u8 a,u8 b){do{if(a<9||b<23)break;return 0;}while(0);return exam_subject_ratings[a*24+b];}
void exam_begin(u8*a,u8 b,u8 c,u8 d){u8 t;exam_reset_state(a);a[0]=1;a[0x34]=1;a[4]=b;a[5]=c;t=items_get_or_default(board_player_table,b)[9];a[0x3d]=1;a[7]=t;a[0x12]=d;a[6]=1;}
s32 exam_tick_with_fast_forward(s32 a){s32 i;if(pad_api[5](0)&0x200){for(i=0;i<2;i++){if(board_exam_tick(a))return 1;}return 0;}return board_exam_tick(a);}
