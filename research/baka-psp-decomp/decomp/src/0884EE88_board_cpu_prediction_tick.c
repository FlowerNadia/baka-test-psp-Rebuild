typedef struct {u8 left,result,pad[2];u8 data[5];u8 id,which;} Action;
s32 board_collect_entity_neighbors(void*);s32 board_tile_kind(u8);void board_player_reset(void*);void board_cpu_landing_tree_reset(void*);s32 board_warp_destination(u8);void board_player_relocate(void*,s32);u8 board_random_exit_slot(u8,u8);s32 board_neighbor_at(u8,u8);s32 board_cpu_route_request_tick(void*,u8);void board_cpu_build_landing_tree(void*,void*,u8);u8 board_cpu_landing_first_direction(void*);void board_player_mark_current_checkpoint(void*);
u8 board_cpu_prediction_tick(Action *a){
s32 work[139];void *p=&a->data;s32 state=board_collect_entity_neighbors(p);u8 id=a->id,which=a->which;s32 mode=board_tile_kind(id);s32 r;
board_player_reset(work+1);board_cpu_landing_tree_reset(work);
if(!a->left){a->result=a->id;return a->result;}
if(state==0){if(mode==2){board_player_relocate(p,board_warp_destination(id));}else return 0;}
else if(state==1){board_player_relocate(p,board_neighbor_at(id,board_random_exit_slot(id,which)));a->left--;}
else if(state>=2){r=board_cpu_route_request_tick(p,a->left);if(r>=0){board_player_relocate(p,board_neighbor_at(id,(u8)r));a->left--;}
else if(r==-2){board_cpu_build_landing_tree(work,p,a->left);board_player_relocate(p,board_neighbor_at(id,board_cpu_landing_first_direction(work)));a->left--;}}
board_player_mark_current_checkpoint(p);if(!a->left){a->result=a->id;return a->result;}return 255;
}