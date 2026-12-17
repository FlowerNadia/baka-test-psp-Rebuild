extern s32 board_tile_count(void),board_tile_owner(u8),board_tile_price(u8),board_tile_kind(u8);
extern s32 board_cpu_score_property(void*,u8,s32);
extern void *items_get_or_default(void*,s32);
extern u8 board_player_table[];
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
u8 board_cpu_pick_opponent_card_tile(void *a){
s32 n=board_tile_count();s32 value=0;u8 best=255;s32 i;
for(i=0;i<n;i++){
u8 id=i;
if(board_tile_kind(id)==3){
s32 owner=board_tile_owner(id);
if(owner!=255&&owner!=F(a,u8,30)){
if(F(a,u16,10)-F(items_get_or_default(board_player_table,owner),u16,10)>=6000){
s32 v=board_cpu_score_property(a,id,2);
if(v>=6&&v>=value){value=v;best=id;}
}else if(F(a,s32,0)>=board_tile_price(id)*2){
s32 v=board_cpu_score_property(a,id,1);if(v>=6){value=v;best=id;}
}}}}
return best;}