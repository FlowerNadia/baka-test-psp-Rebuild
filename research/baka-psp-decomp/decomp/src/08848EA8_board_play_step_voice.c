typedef struct {u8 index;u8 pad;u8 count;} Cycle48;
extern s32 (*pad_api[])(s32);
s32 board_collect_entity_neighbors(void*);
u8 board_step_voice_cycle_length(void*,void*,u8);
void voice_play_group_for_character(u8,u8);
void board_play_step_voice(Cycle48 *a,void *b,u8 c) {
 if(a->index==0) {
  if(board_collect_entity_neighbors(b)<2) a->count=board_step_voice_cycle_length(a,b,c);
  else if(board_collect_entity_neighbors(b)>=2) a->count=1;
 }
 if(!(pad_api[5](0)&512)) {
  s32 n=a->count;
  {

   switch(n) {
    case 1:voice_play_group_for_character(10,((u8*)b)[9]);break;
    case 2:voice_play_group_for_character((u8)(a->index+11),((u8*)b)[9]);break;
    case 3:voice_play_group_for_character((u8)(a->index+13),((u8*)b)[9]);break;
    case 4:voice_play_group_for_character((u8)(a->index+16),((u8*)b)[9]);break;
    case 5:voice_play_group_for_character((u8)(a->index+20),((u8*)b)[9]);break;
    case 6:voice_play_group_for_character((u8)(a->index+25),((u8*)b)[9]);break;
   }
  }
 }
 a->index++;
 if(a->index>=a->count)a->index=0;
}
