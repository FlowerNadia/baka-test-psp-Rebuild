typedef struct {u8 data[40];} Item;typedef struct {u8 count,pad[3];Item item[5];} Items;
extern void board_player_export_core(void*,void*),board_player_import_core(void*,void*),board_player_set_visual_state(void*,s32);extern s32 board_player_has_any_flags(void*,s32);
void *items_get_or_default(Items*p,s32 i){if(i>=p->count)return &p->item[4];return &p->item[i];}
void board_players_export_cores(Items*p,u8*q){s32 i;for(i=0;i<p->count;i++)board_player_export_core(&p->item[i],q+i*20);}
void board_players_import_cores(Items*p,u8*q){s32 i;for(i=0;i<p->count;i++){board_player_import_core(&p->item[i],q+i*20);if(board_player_has_any_flags(&p->item[i],2))board_player_set_visual_state(&p->item[i],7);}}
s32 board_players_character_on_tile(Items*p,s32 a,s32 b){s32 i;a&=255;b&=255;for(i=0;i<p->count;i++){if(((u8*)items_get_or_default(p,i))[9]==b){if(((u8*)items_get_or_default(p,i))[5]==a)return 1;return 0;}}return 0;}