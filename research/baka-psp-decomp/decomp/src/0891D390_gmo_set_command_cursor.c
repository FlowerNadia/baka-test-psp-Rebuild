extern s32 gmo_command_context[],gmo_command_cursor,gmo_resolved_world_matrix,D_08AEA630;
extern void gmo_bone_bind_draw_matrices(s32,s32,s32,s32);
extern s32 gmo_material_apply_pass(s32,s32,s32);
void gmo_set_command_cursor(s32 a){gmo_command_cursor=a;}
s32 gmo_get_resolved_world_matrix(void){return gmo_resolved_world_matrix;}
void gmo_bind_cached_bone_matrices(s32 a,s32 b,s32 c,s32 d){if(!d){if(gmo_command_context[8]==a)return;gmo_command_context[8]=a;}else D_08AEA630=0;gmo_bone_bind_draw_matrices(a,b,c,d);}
s32 gmo_apply_cached_material_pass(s32 a,s32 b,s32 c){if(gmo_command_context[9]!=a||gmo_command_context[11]!=c){gmo_command_context[9]=a;gmo_command_context[11]=c;gmo_command_context[12]=gmo_material_apply_pass(a,b,c);}return gmo_command_context[12];}