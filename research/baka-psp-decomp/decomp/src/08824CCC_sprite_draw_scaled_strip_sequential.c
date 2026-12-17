typedef struct {u32 a;u16 width,height;} SizeRec;
typedef struct {void *a;SizeRec *sizes;u32 c,d;} Resource;
typedef struct {u32 a,b;s16 x,y;u32 d;} Draw;
extern Resource sprite_resource_table[];
extern Draw sprite_draw_state;
extern s32 sprite_active_resource;
extern SizeRec sprite_stretch_descriptor;
extern u16 sprite_prepare_scaled_width_about_point(u16, s32, u16, s16, s16, s16, s16, s32, f32);
extern void draw_textured_tile(Draw *, SizeRec *, s32, s32);

void sprite_draw_scaled_strip_sequential(u16 id, u16 width, s16 x, s16 y, s16 cx, s16 cy, s32 color, f32 scale) {
    s16 pos;
    u16 size;
    sprite_prepare_scaled_width_about_point(id & 0xFFFF, -1, sprite_resource_table[sprite_active_resource].sizes[id].width, x, y, cx, cy, color, scale);
    draw_textured_tile(&sprite_draw_state, &sprite_stretch_descriptor, 0, 0);
    pos = sprite_draw_state.x;
    size = sprite_stretch_descriptor.width;
    sprite_prepare_scaled_width_about_point((u16)(id + 1), -1, width, pos, y, cx, cy, color, scale);
    sprite_draw_state.x = pos + size;
    draw_textured_tile(&sprite_draw_state, &sprite_stretch_descriptor, 0, 0);
    pos = sprite_draw_state.x;
    size = sprite_stretch_descriptor.width;
    sprite_prepare_scaled_width_about_point((u16)(id + 2), -1, sprite_resource_table[sprite_active_resource].sizes[id].width, pos, y, cx, cy, color, scale);
    sprite_draw_state.x = pos + size;
    draw_textured_tile(&sprite_draw_state, &sprite_stretch_descriptor, 0, 0);
}
