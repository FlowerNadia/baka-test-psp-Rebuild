typedef struct {
    s32 a;
    u32 b;
    s16 x, y, z, pad;
} State;

typedef struct {
    u32 xy;
    u16 w, h;
} Pair;

typedef struct {
    void *unk;
    Pair *rects;
    u32 *textures;
    u32 count;
} SpriteBank;

extern SpriteBank sprite_resource_table[];
extern s32 sprite_active_resource;
extern State sprite_draw_state;
extern Pair sprite_stretch_descriptor;
extern void sprite_set_pos_color(s16, s16, s32, s32);
extern void draw_textured_tile(State *, Pair *, s32, s32);

void sprite_draw_centered_scaled_custom(u16 id, Pair *input, s16 x, s16 y, s32 a, s32 b, f32 scale) {
    s32 slot = sprite_active_resource;
    if (id < sprite_resource_table[slot].count) {
        u16 w, h;
        s32 dx, dy;
        *(u64 *)&sprite_stretch_descriptor = *(u64 *)&sprite_resource_table[slot].rects[id];
        w = sprite_stretch_descriptor.w;
        h = sprite_stretch_descriptor.h;
        sprite_stretch_descriptor.w = (s32)(w * scale);
        sprite_stretch_descriptor.h = (s32)(h * scale);
        sprite_draw_state.a = sprite_resource_table[slot].textures[id];
        dx = w - sprite_stretch_descriptor.w;
        dy = h - sprite_stretch_descriptor.h;
        sprite_set_pos_color((s16)(x + (u16)(dx >> 1)), (s16)(y + (u16)(dy >> 1)), a, b);
        *(u64 *)&sprite_stretch_descriptor = *(u64 *)input;
        sprite_stretch_descriptor.w = (s32)(sprite_stretch_descriptor.w * scale);
        sprite_stretch_descriptor.h = (s32)(sprite_stretch_descriptor.h * scale);
        draw_textured_tile(&sprite_draw_state, &sprite_stretch_descriptor, 0, 0);
    }
}
