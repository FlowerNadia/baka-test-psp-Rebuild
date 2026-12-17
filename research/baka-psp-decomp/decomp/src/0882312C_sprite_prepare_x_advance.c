typedef struct { s32 a; u32 b; s16 x,y,z,pad; } State;
typedef struct { u32 a,b; } Pair;
typedef struct { void *a; Pair *entries; void *c; u32 count; } Table;
extern State sprite_draw_state;
extern Table sprite_resource_table[];
extern s32 sprite_active_resource;
extern Pair sprite_stretch_descriptor; extern u32 D_089729C4;
void sprite_set_packed_uv(s32 a){sprite_draw_state.a=a;}
void sprite_set_position(s16 a,s16 b){sprite_draw_state.x=a;sprite_draw_state.y=b;}
void sprite_set_aux_alpha_rgb(s32 a,s32 b,s32 c){((u8*)&sprite_draw_state)[7]=b;sprite_draw_state.b=(sprite_draw_state.b&0xff000000)|(c&0xffffff);sprite_draw_state.z=a;}
void sprite_prepare_x_advance(u16 a,u16 b){Table *t=&sprite_resource_table[sprite_active_resource];if(a<t->count){*(u64*)&sprite_stretch_descriptor=*(u64*)&t->entries[a];((u16*)&sprite_stretch_descriptor)[2]=b;}}