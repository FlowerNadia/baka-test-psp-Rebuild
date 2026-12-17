typedef struct{u8 pad[0x54];u8 flag,p55[3];u8 a[4],b[4];s16 c[4];} Out;
typedef struct{u8 pad[0x47];u8 flag;} In;
typedef struct{u8 count;} Collection;
typedef struct{s32 value;u8 pad[5];u8 byte9;} Item;
extern Out game_runtime_flags;extern In board_scene_state;extern Collection board_player_table;
extern s32 board_players_level_rank(Collection*,s32,s32);extern Item*items_get_or_default(Collection*,s32);extern s8 board_player_sum_tile_levels(Item*);
void board_export_ranked_results(void){s32 i,limit;game_runtime_flags.flag=board_scene_state.flag;i=0;if(i<board_player_table.count)do{s32 n=board_players_level_rank(&board_player_table,i&255,1);Out*p; s8 b=board_player_sum_tile_levels(items_get_or_default(&board_player_table,i));p=(Out*)(n+(s32)&game_runtime_flags);p->b[0]=b;game_runtime_flags.c[n]=items_get_or_default(&board_player_table,i)->value;{u8 v=items_get_or_default(&board_player_table,i)->byte9;limit=board_player_table.count;i++;p->a[0]=v;}}while(i<limit);}