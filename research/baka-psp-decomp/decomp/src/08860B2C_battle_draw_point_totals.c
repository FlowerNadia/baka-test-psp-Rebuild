typedef struct {u8 pad[8];s16 alpha;u8 pad2[0x21c-10];s16 left;u8 pad3[0x258-0x21e];s16 right;} PanelState;
extern PanelState D_08B0FEF8;
extern struct {u8 pad[0x420];u8 *texture;} sprite_resource_table;
extern void sprite_set_active_resource(s32),texture_bind_direct(void*,s32,s32),ui_draw_decimal_at(s32,s16,s32,s32,u32,s32,s32);
extern u32 battle_point_digit_color(s16);
void battle_draw_point_totals(void){
 u32 alpha,c; PanelState *state=&D_08B0FEF8;
 sprite_set_active_resource(66);
 texture_bind_direct(sprite_resource_table.texture+12,0,0);
 alpha=(s16)(state->alpha*76/255)<<24;
 c=battle_point_digit_color(state->left);ui_draw_decimal_at(16,state->left,8,238,alpha|c,3,5);
 c=battle_point_digit_color(state->right);ui_draw_decimal_at(16,state->right,352,238,alpha|c,3,5);
 alpha=state->alpha<<24;
 c=battle_point_digit_color(state->left);ui_draw_decimal_at(16,state->left,8,238,alpha|c,1,5);
 alpha=state->alpha<<24;
 c=battle_point_digit_color(state->right);ui_draw_decimal_at(16,state->right,352,238,alpha|c,1,5);
}