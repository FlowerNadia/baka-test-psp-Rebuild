typedef struct{u32 p[5];u32 flags;u8 pad[0x6c];s32 zero,kind; union {f32 f;u32 u;} value;} State;
extern State gmo_command_context;
void gmo_set_morph_position(f32 f){union{f32 f;u32 u;}v;v.f=f;gmo_command_context.value.u=v.u;gmo_command_context.zero=0;gmo_command_context.kind=8;gmo_command_context.flags|=32;}