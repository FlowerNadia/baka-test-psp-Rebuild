typedef struct { u16 a, b, w, h; } Sprite24;
typedef struct { s32 a; Sprite24 *data; s32 *handles; u32 count; } Bank24;
typedef struct { s32 handle, a; s16 x, y; s32 b; } Out24;
extern Bank24 sprite_resource_table[];
extern Out24 sprite_draw_state;
extern s32 sprite_active_resource;
extern s32 sprite_stretch_descriptor;
void draw_textured_tile(void *, void *, s32, s32);
void sprite_prepare_x_advance(s32, s32);

static inline void draw_sprite(u16 id) {
    if (id < sprite_resource_table[sprite_active_resource].count) {
        sprite_draw_state.handle = sprite_resource_table[sprite_active_resource].handles[id];
        draw_textured_tile(&sprite_draw_state, &sprite_resource_table[sprite_active_resource].data[id], 0, 0);
    }
}

static inline void draw_stretch(u16 id) {
    if (id < sprite_resource_table[sprite_active_resource].count) {
        sprite_draw_state.handle = sprite_resource_table[sprite_active_resource].handles[id];
        draw_textured_tile(&sprite_draw_state, &sprite_stretch_descriptor, 0, 0);
    }
}

void sprite_draw_horizontal_strip(u16 a, u16 b) {
    draw_sprite(a);
    sprite_draw_state.x += sprite_resource_table[sprite_active_resource].data[a].w;
    a++;
    sprite_prepare_x_advance(a, b);
    draw_stretch(a);
    sprite_draw_state.x += b;
    a++;
    draw_sprite(a);
}
