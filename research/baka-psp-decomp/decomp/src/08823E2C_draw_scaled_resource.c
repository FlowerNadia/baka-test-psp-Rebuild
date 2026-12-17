typedef struct {s32 a;u32 b;s16 x,y,z,pad;} State;
typedef struct {u32 a;u16 x,y;} Pair;
typedef struct {void*a;Pair*entries;u32*indices;u32 count;} Table;
extern Table sprite_resource_table[];extern s32 sprite_active_resource;extern Pair sprite_stretch_descriptor;extern State sprite_draw_state;
extern void draw_textured_tile(State*,Pair*,s32,s32);extern void sprite_set_pos_color(s16,s16,s32,s32);
void draw_scaled_resource(u16 a,s16 x,s16 y,s32 b,s32 c,f32 scale) {
 Table*t=&sprite_resource_table[sprite_active_resource]; u32 *item;
 if(a<t->count) {
 *(u64*)&sprite_stretch_descriptor=*(u64*)&t->entries[a];
 item=t->indices;
 sprite_stretch_descriptor.x=(s32)(sprite_stretch_descriptor.x*scale);
 sprite_stretch_descriptor.y=(s32)(sprite_stretch_descriptor.y*scale);
 sprite_draw_state.a=item[a];
 sprite_set_pos_color(x,y,b,c);
 draw_textured_tile(&sprite_draw_state,&sprite_stretch_descriptor,0,0);
 }
}
