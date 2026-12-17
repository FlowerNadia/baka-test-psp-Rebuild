typedef struct { s32 a,b; } Pair;
typedef struct { s32 a; Pair *pairs; s32 *values; u32 count; } Table;
typedef struct { Pair pair; s32 value, flags; s16 x,y,z,w; } State;
extern Table sprite_resource_table[]; extern s32 sprite_active_resource; extern State sprite_tile_scratch;
extern void draw_textured_tile(s32 *, State *, u8, u8);
s32 sprite_get_packed_uv(u16 n) { Table *t=&sprite_resource_table[sprite_active_resource]; if(n<t->count)return t->values[n]; return 0; }
void sprite_tile_draw_id_uv(u16 n,s32 v,u16 a,u16 b) { Table *t=&sprite_resource_table[sprite_active_resource]; if(n<t->count) { *(u64*)&sprite_tile_scratch=*(u64*)&t->pairs[n]; sprite_tile_scratch.value=v; draw_textured_tile(&sprite_tile_scratch.value,&sprite_tile_scratch,(u8)a,(u8)b); } }
void sprite_tile_draw_id(u16 n,u16 a,u16 b) { Table *t=&sprite_resource_table[sprite_active_resource]; if(n<t->count) { *(u64*)&sprite_tile_scratch=*(u64*)&t->pairs[n]; sprite_tile_scratch.value=t->values[n]; draw_textured_tile(&sprite_tile_scratch.value,&sprite_tile_scratch,(u8)a,(u8)b); } }
void sprite_tile_set_pos_color(s16 a,s16 b,s32 c,s32 d) { sprite_tile_scratch.flags=d; sprite_tile_scratch.x=a; sprite_tile_scratch.y=b; sprite_tile_scratch.z=c; sprite_tile_scratch.w=0; }