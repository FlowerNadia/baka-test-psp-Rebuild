extern s32 D_08AE9C88;
extern s32 gu_set_light_type_position(s32,s32,s32,s32,s32);
s32 gu_set_light(s32 a,s32 b,s32 c,s32 d){return gu_set_light_type_position(D_08AE9C88,a,b,c,d);}
typedef struct {s32 pad[5];s32 flags;s32 pad18[22];s32 a,b,c,d,e,f;volatile s32 g;f32 h;s32 pad90[15];s32 cc;} State;
extern State gmo_command_context;
void gmo_set_morph_position(f32 f){gmo_command_context.h=f;gmo_command_context.flags|=0x20;gmo_command_context.g=8;gmo_command_context.f=0;}
void gmo_set_bone_matrix_array(s32 a,s32 b){s32 t;if(b||gmo_command_context.b){gmo_command_context.a=a;gmo_command_context.flags|=0x10;gmo_command_context.b=b;gmo_command_context.e=0;if(gmo_command_context.cc>=0)gmo_command_context.flags|=0x200;}}
void gmo_set_bone_matrix_indices(s32 a,s32 b){if(b||gmo_command_context.d){gmo_command_context.c=a;gmo_command_context.d=b;gmo_command_context.flags|=0x10;}}