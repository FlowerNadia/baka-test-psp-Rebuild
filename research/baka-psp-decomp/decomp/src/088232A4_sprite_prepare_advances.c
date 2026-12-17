typedef struct { s32 a; u32 b; s16 x,y,z,pad; } State;
typedef struct { u32 a,b; } Pair;
typedef struct { void *a; Pair *entries; u32 *indices; u32 count; } Table;
extern State sprite_draw_state; extern Table sprite_resource_table[]; extern s32 sprite_active_resource; extern Pair sprite_stretch_descriptor; extern u32 D_089729C4;
extern void sprite_set_pos_color(s16,s16,s32,s32);extern void draw_textured_tile(State*,Pair*,s32,s32);
void sprite_set_tile_size(u16 a,u16 b){((u16*)&sprite_stretch_descriptor)[0]=a;((u16*)&sprite_stretch_descriptor)[2]=a;((u16*)&sprite_stretch_descriptor)[1]=b;((u16*)&sprite_stretch_descriptor)[3]=b;}
void sprite_draw_id_at(u16 a,s16 b,s16 c,s32 d,s32 e){Table*t;sprite_set_pos_color(b,c,d,e);t=&sprite_resource_table[sprite_active_resource];if(a<t->count){sprite_draw_state.a=t->indices[a];draw_textured_tile(&sprite_draw_state,&t->entries[a],0,0);}}
void sprite_prepare_advances(u16 a,u16 b,u16 c){Table*t=&sprite_resource_table[sprite_active_resource];if(a<t->count){*(u64*)&sprite_stretch_descriptor=*(u64*)&t->entries[a];((u16*)&sprite_stretch_descriptor)[2]=b;((u16*)&sprite_stretch_descriptor)[3]=c;}}
void sprite_prepare_height(u16 a,u16 b){Table*t=&sprite_resource_table[sprite_active_resource];if(a<t->count){*(u64*)&sprite_stretch_descriptor=*(u64*)&t->entries[a];((u16*)&sprite_stretch_descriptor)[1]=b;((u16*)&sprite_stretch_descriptor)[3]=b;}}