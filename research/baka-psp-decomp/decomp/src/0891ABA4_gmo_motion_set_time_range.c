void gmo_motion_set_time_range(volatile f32*p,f32 a,f32 b){if(p){p[12]=b;p[11]=a;}}
typedef struct{u8 pad[20];u32 flags;u8 pad2[108];s32 x,y;}State;extern State gmo_command_context;
void gmo_set_morph_weights(s32 a,s32 b){gmo_command_context.y=b;gmo_command_context.flags|=32;gmo_command_context.x=a;}