extern void*gmo_alloc_pool0(s32);extern void gmo_free_pool0(void*);
s32 gmo_replace_array(void**a,s32 b){void*p=*a;s32 r;if(p)gmo_free_pool0(p);r=1;if(b>0){p=gmo_alloc_pool0(b);*a=p;return p!=0;}else *a=0;return r;}
f32 gmo_half_to_float(u32 a){u32 e=__builtin_allegrex_ext(a,10,5);union{u32 u;f32 f;}v;if(a&0x7fff)e+=112;v.u=((a&0x8000)<<16)|((a&1023)<<13)|(e<<23);return v.f;}
typedef struct{u32 pad[5];u32 flags;u32 q[14];s32 a,b,c;u32 gap;f32 f;s32 x,y,z;} State;
extern State gmo_command_context;
void gmo_set_material_colors(s32*a,s32*b,s32*c,f32 f){gmo_command_context.a=*a;gmo_command_context.f=f;gmo_command_context.b=*b;gmo_command_context.c=*c;gmo_command_context.flags|=2;}
void gmo_set_blend_function(s32 a,s32 b,s32 c){gmo_command_context.x=a;gmo_command_context.y=b;gmo_command_context.z=c;gmo_command_context.flags|=4;}