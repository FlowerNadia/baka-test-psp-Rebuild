/* identical to gmo_copy_pool0_array (matched), with its names changed by decompdecomp */
extern s32 gmo_command_mask;
void gmo_set_command_mask(s32 a){gmo_command_mask=a;}
typedef union {struct {s32 *out,*remain; s32 used,total; u32 flags;}h;s32 w[52];} State;
extern State gmo_command_context;
s32 gmo_commit_command_list(void){s32 r=0; s32 total=gmo_command_context.h.total;if(total){s32 used=gmo_command_context.h.used;s32 *out=gmo_command_context.h.out,*rem=gmo_command_context.h.remain;r=1;total-=used;*out=used;if(rem)*rem=total;}return r;}
void gmo_emit_render_flag_changes(void);void gmo_emit_material_colors_and_power(void);void gmo_emit_blend_function(void);void gmo_emit_uv_transform(void);void gmo_emit_texture_map_mode(void);
void gmo_restore_render_defaults(void){if(gmo_command_context.h.flags&4){gmo_command_context.w[16]=0xFCFF;gmo_command_context.w[13]=-1;gmo_emit_render_flag_changes();gmo_command_context.w[20]=-1;gmo_command_context.w[21]=-1;gmo_command_context.w[22]=0;gmo_command_context.w[24]=0;gmo_command_context.w[46]=0;gmo_emit_material_colors_and_power();gmo_command_context.w[26]=6;gmo_command_context.w[27]=7;gmo_command_context.w[25]=0;gmo_emit_blend_function();gmo_command_context.w[51]=-1;gmo_command_context.w[41]=0;gmo_command_context.w[39]=0;gmo_command_context.w[40]=0;gmo_emit_uv_transform();gmo_emit_texture_map_mode();}}
s32 gmo_replace_pool1_array(void*,s32);void *libc_copy_bytes(void*,const void*,s32);
s32 gmo_copy_pool1_array(void **a,void*b,s32 c){s32 r;if(gmo_replace_pool1_array(a,c)){libc_copy_bytes(*a,b,c);r=1;}else r=0;return r;}
