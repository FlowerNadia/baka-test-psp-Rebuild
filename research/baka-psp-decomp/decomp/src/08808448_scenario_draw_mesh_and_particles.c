void scenario_update_and_draw_grid_effect(s32,s32,s32); void particles_draw_layer(s32,s32,s32);
s32 slot_get_flagged_transition_alpha(s32); s32 slot1_get_deferred_draw_status(void); void slot1_flush_deferred_draw(void);
void sprite_set_active_resource(s32); void texture_bind_with_offsets(void*,s32,s32);
extern struct {u8 pad[0x60]; u8 *p;} sprite_resource_table;
extern struct {u8 pad[0x1D2]; u8 flag;} dialogue_script_state;
void scenario_draw_mesh_and_particles(u8 a){
 if(a==1 && slot1_get_deferred_draw_status()){
 slot1_flush_deferred_draw();
 scenario_update_and_draw_grid_effect(0,(u16)slot_get_flagged_transition_alpha(1),5);
 if(dialogue_script_state.flag){sprite_set_active_resource(6);texture_bind_with_offsets(sprite_resource_table.p+12,1,1);particles_draw_layer(0,(u16)slot_get_flagged_transition_alpha(1),5);}
 }else if(a==0){
 scenario_update_and_draw_grid_effect(1,255,3);
 if(dialogue_script_state.flag){sprite_set_active_resource(6);texture_bind_with_offsets(sprite_resource_table.p+12,1,1);particles_draw_layer(1,255,3);}
 }
}