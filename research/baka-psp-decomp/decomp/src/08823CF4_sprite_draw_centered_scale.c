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

void sprite_draw_centered_scale(u16 index, u16 x, u16 y, s32 mode, s32 color, f32 scale) {
    s32 slot = sprite_active_resource;
    if (index < sprite_resource_table[slot].count) {
        u16 w, h;
        s32 dx, dy;
        *(u64 *)&sprite_stretch_descriptor = *(u64 *)&sprite_resource_table[slot].rects[index];
        w = sprite_stretch_descriptor.w;
        h = sprite_stretch_descriptor.h;
        sprite_stretch_descriptor.w = (s32)(w * scale);
        sprite_stretch_descriptor.h = (s32)(h * scale);
        sprite_draw_state.a = sprite_resource_table[slot].textures[index];
        dx = w - sprite_stretch_descriptor.w;
        dy = h - sprite_stretch_descriptor.h;
        sprite_set_pos_color((s16)(x + (u16)(dx >> 1)), (s16)(y + (u16)(dy >> 1)), mode, color);
        draw_textured_tile(&sprite_draw_state, &sprite_stretch_descriptor, 0, 0);
    }
}