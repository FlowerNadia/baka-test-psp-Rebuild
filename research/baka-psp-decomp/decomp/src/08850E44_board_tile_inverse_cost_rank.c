typedef struct {u32 a,value,c,d;} Rank;
extern s32 board_tile_count(void),board_tile_kind(s32);
f32 board_tile_inverse_cost_rank(Rank *p,s32 arg){s32 id=(u8)arg;u32 total=0,less=0;u32 value=p[id].value;s32 i=0;s32 kind=3;Rank*q=p;
while(i<board_tile_count()){if(board_tile_kind((u8)i)==kind){total++;if(i!=id&&q->value<value)less++;}i++;q++;}
return 1.0f-(f32)less/(f32)total;}