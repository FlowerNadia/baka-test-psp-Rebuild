typedef struct {u8 a[4],id,x,y,result,state;} Item;
extern u8 board_player_table[];
extern Item *items_get_or_default(void*,u8);
extern s32 board_direction_between_tiles(u8,s32),board_neighbor_slot_for_direction(u8,u8),board_poll_route_input(Item*),board_choose_cpu_exit(Item*),board_tile_id(u8),board_find_neighbor_slot(u8,u8),board_neighbor_at(u8,s32),board_random_exit_slot(u8,u8),board_player_has_any_flags(Item*,s32),board_collect_entity_neighbors(Item*);
extern void board_player_update_flags(Item*,u32,u8),board_player_set_direction_pose(Item*);
s32 board_choose_exit_step(Item *a){
Item *p=items_get_or_default(board_player_table,a->id);s32 state=board_collect_entity_neighbors(p),result;
a->x=p->x;a->y=p->y;
switch(state){
default:
board_player_update_flags(p,8,1);
if(board_tile_id(a->x)==9 && board_player_has_any_flags(p,16)){
board_player_update_flags(p,8,0);board_player_update_flags(p,16,0);result=board_neighbor_slot_for_direction(a->x,p->result);
}else{if(p->state==1)result=board_choose_cpu_exit(a);else result=board_poll_route_input(a);}
{s32 valid=result<4;goto cleanup;cleanup:board_player_set_direction_pose(p);if(!valid)goto failed;goto done;failed:return 255;done:return result;}
case 0:
result=board_find_neighbor_slot(a->x,a->y);board_neighbor_at(a->x,result);p->result=board_random_exit_slot(a->x,a->y)&255;
board_player_set_direction_pose(p);board_player_update_flags(p,8,0);board_player_update_flags(p,16,0);return result;
case 1:{
s32 tmp;result=board_random_exit_slot(a->x,a->y);tmp=board_neighbor_at(a->x,result);p->result=board_direction_between_tiles(a->x,tmp)&255;
board_player_set_direction_pose(p);board_player_update_flags(p,8,0);board_player_update_flags(p,16,0);return result;}
}}