/* identical to sprite_set_packed_uv (matched), with its names changed by decompdecomp */
typedef struct { s32 a; u32 b; s16 x,y,z,pad; } State;
typedef struct { u32 a,b; } Pair;
typedef struct { void *a; Pair *entries; void *c; u32 count; } Table;
extern State D_0895A330;
extern Table sprite_resource_table[];
extern s32 sprite_active_resource;
extern Pair sprite_stretch_descriptor;
void sprite_state_a_set_value(s32 a){D_0895A330.a=a;}
void sprite_set_position(s16 a,s16 b){D_0895A330.x=a;D_0895A330.y=b;}
void sprite_set_aux_alpha_rgb(s32 a,s32 b,s32 c){((u8*)&D_0895A330)[7]=b;D_0895A330.b=(D_0895A330.b&0xff000000)|(c&0xffffff);D_0895A330.z=a;}
void sprite_prepare_x_advance(u16 a,u16 b){Table *t=&sprite_resource_table[sprite_active_resource];if(a<t->count){sprite_stretch_descriptor=t->entries[a];((u16*)&sprite_stretch_descriptor)[2]=b;}}