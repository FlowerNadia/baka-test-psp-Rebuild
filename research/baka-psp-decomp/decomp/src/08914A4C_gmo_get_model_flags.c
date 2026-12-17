s32 gmo_get_render_command_mask(s32 *p){s32 r=0;if(p)r=p[20];return r;}
void gmo_set_model_flags(u32 *p,u32 mask,u32 bits){if(p)p[21]=(p[21]&~mask)|(mask&bits);}
s32 gmo_get_model_flags(s32 *p){s32 r=0;if(p)r=p[21];return r;}
void gmo_set_mesh_filter_mask(u32 *p,u32 v){if(p)p[22]=(p[22]&0xFFFF0000)|(v&0xFFFF);}