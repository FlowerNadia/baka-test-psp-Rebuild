typedef struct {u8 zero,active,id,pad,extra;} Menu8;
typedef struct {u8 pad[0x84];u8 mode;u8 pad85[3];Menu8 menu;u8 pad8d[0xa7];s32 object;} Global8;
extern Global8 board_scene_state;
extern struct {u8 pad[0x370];u8 *object;} sprite_resource_table;
extern u8 D_FF808080[];
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),board_draw_panel(s32,s32,s32,s32,s32,s32),board_draw_choice_rows(s32,s32,s32,u8,s32),sprite_draw_id_at(u16,s16,s16,s32,s32),board_tile_menu_draw_footer(void),text_block_draw_all(s32,s32,s32,s32),board_dialogue_draw(s32,s32);
extern s32 board_can_buy_out_tile(void),board_can_afford_equipment(void),board_can_afford_price_raise(void),board_can_challenge_owner(void);
void board_tile_menu_draw(void){
 Menu8 *p=&board_scene_state.menu;
 if(p->active){
 sprite_set_active_resource(55);texture_bind_with_offsets(sprite_resource_table.object+12,0,0);
 if(board_scene_state.mode==2){
 sprite_set_active_resource(55);texture_bind_with_offsets(sprite_resource_table.object+12,0,0);
 board_draw_panel(0,134,184,196,18,-1);board_draw_choice_rows(346,184,2,p->id,-1);
 if(board_can_afford_price_raise())sprite_draw_id_at(37,354,193,65535,-1);
 else sprite_draw_id_at(37,354,193,65535,(s32)D_FF808080);
 sprite_draw_id_at(38,354,209,65535,-1);
 }else if(board_scene_state.mode==1){
 sprite_set_active_resource(55);texture_bind_with_offsets(sprite_resource_table.object+12,0,0);
 board_draw_panel(0,162,184,140,18,-1);board_draw_choice_rows(318,184,2,p->id,-1);
 if(board_can_afford_equipment())sprite_draw_id_at(37,326,193,65535,-1);
 else sprite_draw_id_at(37,326,193,65535,(s32)D_FF808080);
 sprite_draw_id_at(38,326,209,65535,-1);
 }else if(board_scene_state.mode==0){
 sprite_set_active_resource(55);texture_bind_with_offsets(sprite_resource_table.object+12,0,0);
 board_draw_panel(0,183,184,98,18,-1);board_draw_choice_rows(297,184,3,p->id,-1);
 if(board_can_buy_out_tile())sprite_draw_id_at(39,305,193,65535,-1);
 else sprite_draw_id_at(39,305,193,65535,(s32)D_FF808080);
 if(board_can_challenge_owner())sprite_draw_id_at(40,305,209,65535,-1);
 else sprite_draw_id_at(40,305,209,65535,(s32)D_FF808080);
 sprite_draw_id_at(41,305,225,65535,-1);
 }
 board_tile_menu_draw_footer();text_block_draw_all(board_scene_state.object,0,0,-1);
 }
 if(p->extra)board_dialogue_draw(-1,0);
}