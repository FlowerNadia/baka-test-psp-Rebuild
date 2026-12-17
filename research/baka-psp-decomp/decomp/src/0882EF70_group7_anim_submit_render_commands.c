extern s32 group7_anim_is_ready(void);
extern void gu_enable_state(s32);
extern void gu_set_texture_filter(s32,s32);
extern void gu_emit_scaled_s8_command_c8(s32,f32);
extern void gu_set_texture_map_mode(s32,s32,s32);
extern s32 gim_texture_get_render_flags(s32);
extern f32 gim_texture_get_lod_bias(s32);
extern void gim_texture_submit_all(s32);
extern s32 group7_anim_configs,group7_anim_handle;
extern u16 group7_anim_state;
void group7_anim_submit_render_commands(void){s32 p;if(group7_anim_is_ready() && group7_anim_handle){gu_enable_state(9);gu_set_texture_map_mode(0,0,0);if(*(u16*)(group7_anim_state*40+(s32)&group7_anim_configs+18))gu_set_texture_filter(7,1);p=group7_anim_handle;gim_texture_submit_all(p);if(gim_texture_get_render_flags(p)&1)gu_emit_scaled_s8_command_c8(1,gim_texture_get_lod_bias(p));else gu_emit_scaled_s8_command_c8(0,0.f);}}