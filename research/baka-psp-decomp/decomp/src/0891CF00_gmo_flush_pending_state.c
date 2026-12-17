typedef struct {u8 pad[16];u32 enabled,pending;} Pending;
extern Pending gmo_command_context;
extern void gmo_emit_render_state_object(void),gmo_emit_render_flag_changes(void),gmo_emit_material_colors_and_power(void),gmo_emit_blend_function(void),gmo_emit_bone_matrices(void),gmo_emit_morph_weights(void),gmo_emit_world_matrix(void),gmo_resolve_color_multiplier(void),gmo_emit_uv_transform(void),gmo_emit_patch_divisions(void),gmo_emit_texture_map_mode(void);
void gmo_flush_pending_state(void){
u32 flags=gmo_command_context.pending,enabled;
if(flags){
enabled=gmo_command_context.enabled;
if(enabled&2){
if(flags&16)gmo_emit_bone_matrices();
if(flags&32)gmo_emit_morph_weights();
if(flags&256)gmo_emit_world_matrix();
if(flags&2048)gmo_emit_patch_divisions();
}
if(enabled&4){
if(flags&1){gmo_emit_render_flag_changes();flags=gmo_command_context.pending;}
if(flags&1024)gmo_resolve_color_multiplier();
if(flags&2)gmo_emit_material_colors_and_power();
if(flags&4)gmo_emit_blend_function();
if(flags&512)gmo_emit_uv_transform();
if(flags&4096)gmo_emit_texture_map_mode();
}
if(enabled&8){if(flags&32768)gmo_emit_render_state_object();}
gmo_command_context.pending=0;
}
}