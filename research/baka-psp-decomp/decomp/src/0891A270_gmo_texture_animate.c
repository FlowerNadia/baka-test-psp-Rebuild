extern s32 D_08AE9C88;extern void gu_set_material_colors(s32,s32,s32,s32,s32);
void gu_set_model_colors(s32 a,s32 b,s32 c,s32 d){gu_set_material_colors(D_08AE9C88,a,b,c,d);}
extern void gim_anim_update(s32,s32);void gmo_texture_animate(void*a,s32 b,s32 c){if(a)gim_anim_update(*(s32*)((u8*)a+16),c);}
void gmo_motion_set_time_range(f32*p,f32 a,f32 b){if(p){p[12]=b;p[11]=a;}}
typedef struct{u8 pad[20];u32 flags;u8 pad2[108];s32 x,y;}State;extern State gmo_command_context;
void gmo_set_morph_weights(s32 a,s32 b){gmo_command_context.x=a;gmo_command_context.flags|=32;gmo_command_context.y=b;}