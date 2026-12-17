extern s32 board_direction_between_tiles(u8,s32),board_neighbor_at(u8,s32),board_get_move_step_count(void),board_get_steps_taken(void),board_cpu_use_landing_search(void*),board_cpu_route_request_tick(void*,u8),board_cpu_landing_first_direction(void*);
extern void board_cpu_build_landing_tree(void*,void*,u8),board_player_update_flags(void*,s32,s32),board_collect_entity_neighbors(void*);
extern void *items_get_or_default(void*,u8);
extern u8 board_player_table[];
s32 board_choose_cpu_exit(u8*a){
u8*p=items_get_or_default(board_player_table,a[4]);s32 r,n,k;void*q;
board_collect_entity_neighbors(p);r=255;
if(board_cpu_use_landing_search(items_get_or_default(board_player_table,a[4]))!=0){
q=a+8;n=board_get_move_step_count();board_cpu_build_landing_tree(q,p,(u8)(n-board_get_steps_taken()));r=board_cpu_landing_first_direction(q);{s32 t=board_neighbor_at(a[5],r);p[7]=board_direction_between_tiles(a[5],t)&255;}board_player_update_flags(p,8,0);return r;
}else{
q=items_get_or_default(board_player_table,a[4]);n=board_get_move_step_count();k=board_cpu_route_request_tick(q,(u8)(n-board_get_steps_taken()));
if(k>=0){r=(u8)k;{s32 t=board_neighbor_at(a[5],r);p[7]=board_direction_between_tiles(a[5],t)&255;}board_player_update_flags(p,8,0);}
else if(k==-2){q=a+8;n=board_get_move_step_count();board_cpu_build_landing_tree(q,p,(u8)(n-board_get_steps_taken()));r=board_cpu_landing_first_direction(q);{s32 t=board_neighbor_at(a[5],r);p[7]=board_direction_between_tiles(a[5],t)&255;}board_player_update_flags(p,8,0);}
return r;}}