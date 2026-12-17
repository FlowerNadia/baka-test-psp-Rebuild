typedef struct { s32 a; u32 b; s16 x, y, z, pad; } State;
typedef struct { u32 a, b; } Pair;
typedef struct { void *a; Pair *entries; u32 *indices; u32 count; } Table;
extern State sprite_draw_state;
extern Table sprite_resource_table[];
extern s32 sprite_active_resource;
extern void sprite_set_pos_color(s16, s16, s32, s32);
extern void draw_textured_tile(State *, Pair *, u8, u8);

static inline void draw(u16 a) {
    if (a < sprite_resource_table[sprite_active_resource].count) {
        sprite_draw_state.a = sprite_resource_table[sprite_active_resource].indices[a];
        draw_textured_tile(&sprite_draw_state, &sprite_resource_table[sprite_active_resource].entries[a], 0, 0);
    }
}

void sprite_draw_id_at(u16 a, s16 b, s16 c, s32 d, s32 e) {
    sprite_set_pos_color(b, c, d, e);
    draw(a);
}
