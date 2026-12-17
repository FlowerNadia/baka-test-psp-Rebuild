void sprite_set_active_resource(s32); void texture_bind_with_offsets(void*,s32,s32);
void sprite_draw_id_at(s32,s32,s32,s32,s32);void sprite_draw_x_advance_at(s32,s32,s32,s32,s32,s32);void ui_draw_two_digits_at(s32,s32,s32,s32,s32,s32);
typedef struct {u8 pad[12];s32 x;} Resource;
extern struct {Resource *p;s32 a,b,c;} sprite_resource_table[];
extern u8 board_scene_state[];
void board_draw_remaining_moves(s32 a){
if(board_scene_state[0x25]){
sprite_set_active_resource(0x37);texture_bind_with_offsets(&sprite_resource_table[0x37].p->x,0,0);
if(board_scene_state[0x24]-board_scene_state[0x23]>=10) sprite_draw_x_advance_at(28,150,0,30,65535,a);
else sprite_draw_x_advance_at(28,122,0,30,65535,a);
sprite_draw_id_at(29,122,30,65535,a);sprite_draw_id_at(262,6,22,65535,a);
if(board_scene_state[0x24]-board_scene_state[0x23]>=10) sprite_draw_id_at(263,110,22,65535,a);
else sprite_draw_id_at(263,82,22,65535,a);
ui_draw_two_digits_at(18,board_scene_state[0x24]-board_scene_state[0x23],44,8,a,0);
}}