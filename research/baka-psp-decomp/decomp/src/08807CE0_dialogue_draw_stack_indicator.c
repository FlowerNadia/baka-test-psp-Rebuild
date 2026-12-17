void sprite_set_active_resource(s32);void sprite_anim_step_counter(s32);void sprite_anim_draw_at(s32,s16,s16,s32,s32);void texture_bind_with_offsets(void*,s32,s32);
extern struct{u8 pad[0x4C];u16 a,b;}dialogue_script_state;
extern struct{u8 pad[0x15FF];u8 flag;}system_save_live;
extern struct{u8 pad[3];u8 flag;}scenario_modes;
extern struct{u8 pad[0x60];u8 *p;}sprite_resource_table;
typedef struct{s16 x,y;}Pos;
extern Pos D_089309B0[],D_089309BC[],D_089309C8[];
void dialogue_draw_stack_indicator(s16 x,s16 y,s32 c){
 if(dialogue_script_state.a || dialogue_script_state.b || system_save_live.flag){
 sprite_set_active_resource(6);
 if(!scenario_modes.flag){sprite_anim_step_counter((u8)(dialogue_script_state.b+8));sprite_anim_step_counter((u8)(dialogue_script_state.b+11));}
 sprite_set_active_resource(6);texture_bind_with_offsets(sprite_resource_table.p+12,1,1);
 if(D_089309B0[dialogue_script_state.b].x!=-1){
 sprite_anim_draw_at((u8)(dialogue_script_state.b+11),(s16)(x+D_089309C8[dialogue_script_state.b].x),(s16)(y+D_089309C8[dialogue_script_state.b].y),65535,c);}
 sprite_anim_draw_at((u8)(dialogue_script_state.b+8),(s16)(x+D_089309BC[dialogue_script_state.b].x),(s16)(y+D_089309BC[dialogue_script_state.b].y),65535,c);
 }
}