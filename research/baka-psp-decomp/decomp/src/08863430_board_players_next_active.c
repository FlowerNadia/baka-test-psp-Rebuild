typedef struct {u8 data[40];} Entry6;
typedef struct {u8 count;u8 pad[3];Entry6 entries[4];u8 tail[44];} Collection6;
extern Collection6 board_player_table;
extern s32 select_first_byte_excluding(Collection6*,u8);extern Entry6*items_get_or_default(Collection6*,s32);
extern void board_player_snap_to_tile(Entry6*);extern s32 board_player_has_any_flags(Entry6*,s32);
extern void runtime_construct_array_without_cleanup(void*,s32,s32,void(*)(void*));extern void board_player_construct(void*);
extern void board_player_reset(void*);extern void board_players_clear_count(Collection6*);
Entry6*board_players_pick_other(Collection6*p,u8 a){return &p->entries[select_first_byte_excluding(p,a)];}
void board_players_construct_global(void){runtime_construct_array_without_cleanup(board_player_table.entries,4,40,board_player_construct);board_player_reset(board_player_table.tail);board_players_clear_count(&board_player_table);}
void board_players_snap_to_tiles(Collection6*p){s32 i;for(i=0;i<p->count;i++)board_player_snap_to_tile(items_get_or_default(p,i));}
s32 board_players_next_active(Collection6*p,u8 a){s32 i;u8 n=a+1;for(i=0;i<p->count;i++){if(n>=p->count)n=0;if(board_player_has_any_flags(items_get_or_default(p,n),1))break;n++;}return n;}