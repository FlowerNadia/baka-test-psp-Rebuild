extern s32 D_08AE9C88;
extern void gu_set_context_texture_mode(s32,s32,s32,s32,s32);
void gu_set_texture_mode(s32 a,s32 b,s32 c,s32 d){gu_set_context_texture_mode(D_08AE9C88,a,b,c,d);}
typedef struct {u8 pad[0x14];s32 flags;u8 pad18[0x78];s32 a[3],b[3],c[3];u8 padB4[0x18];s32 mode;} State;
extern State gmo_command_context;
void gmo_set_world_matrix_layer(s32 i,s32 v){if(__builtin_expect(v != 0,1) || gmo_command_context.a[i]){gmo_command_context.a[i]=v;gmo_command_context.flags|=0x100;if(gmo_command_context.mode>=0)gmo_command_context.flags|=0x300;}}
void gmo_set_color_multiplier(s32 i,s32 v){if(__builtin_expect(v != 0,1) || gmo_command_context.c[i]){gmo_command_context.c[i]=v;gmo_command_context.flags|=0x400;}}
void gmo_set_uv_transform_layer(s32 i,s32 v){if(__builtin_expect(v != 0,1) || gmo_command_context.b[i]){gmo_command_context.b[i]=v;gmo_command_context.flags|=0x200;}}