#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void board_snapshot_group_owners(void);void board_card_target_reset(void);void board_card_target_set_auto_goal(u8);void board_reset_tile_picker(void*);void board_focus_picker_target(void*,u8);
u8 *board_get_card_record(u8);void card_use_reset(void*);u8 *items_get_or_default(void*,u8);
typedef struct{u8 b[0x4c];u8 *record;u8 pad[0xc4];u8 sub[0x2c];} G586;
typedef struct{u8 b0,b1,b2,b3,b4,b5;u8 pad[8];s16 h;} P586;
extern G586 board_scene_state;extern u8 board_player_table[];
void card_use_begin(P586*obj,u8 a,u8 b){

void *sub;G586 *g;void *h; s32 one;
card_use_reset(obj);
obj->b1=b;obj->b0=0;obj->b2=a;obj->b3=0;obj->b4=0;obj->b5=1;
{u8 v=board_get_card_record(obj->b1)[2];one=1;h=board_player_table;g=&board_scene_state;sub=g->sub;if(v==one)obj->b5=0;}
obj->h=0;
board_card_target_reset();
if(items_get_or_default(h,a)[8]==one)board_card_target_set_auto_goal(g->record[3]);
board_reset_tile_picker(sub);
if(items_get_or_default(h,a)[8]==one)board_focus_picker_target(sub,g->record[5]);
board_snapshot_group_owners();
}