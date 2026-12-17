typedef struct {s32 a,b;s16 x,y;} Draw300;
typedef struct {u16 a,b,c,d;} Size300;
typedef struct {u8 pad[12];u16 color;} Global300;
extern Global300 render_vertex_state;
void gu_set_texture_map_mode(s32,s32,s32);void gu_set_all_material_colors(s32);void gu_set_sprite_dimensions(s32,u16,s32,u16);void gu_draw_sprite(s16,s16,u16,u16,s32,s32,s32);
void draw_textured_strip_480(Draw300*a,Size300*b){u16 u=0;s16 x=a->x;s32 i;gu_set_texture_map_mode(0,0,0);gu_set_all_material_colors(a->b);gu_set_sprite_dimensions(64,b->b,64,b->d);i=0;do{gu_draw_sprite(x,a->y,render_vertex_state.color,u,0,0,0);u+=64;x+=64;i++;}while(i<7);gu_set_sprite_dimensions(32,b->b,32,b->d);gu_draw_sprite(x,a->y,render_vertex_state.color,u,0,0,0);}