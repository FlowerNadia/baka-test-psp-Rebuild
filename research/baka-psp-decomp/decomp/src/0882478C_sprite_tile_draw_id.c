typedef struct { s32 a, b; } Pair;
typedef struct { s32 a; Pair *pairs; s32 *values; u32 count; } Table;
typedef struct __attribute__((packed)) { u64 v; } Unaligned64;
typedef struct { Unaligned64 pair; s32 value, flags; s16 x, y, z, w; } State;

extern Table sprite_resource_table[];
extern s32 sprite_active_resource;
extern State sprite_tile_scratch;
extern void draw_textured_tile(s32 *, State *, u8, u8);

static inline void draw(u8 a, u8 b) {
    draw_textured_tile(&sprite_tile_scratch.value, &sprite_tile_scratch, a, b);
}

void sprite_tile_draw_id(u16 n, u16 a, u16 b) {
    s32 idx = sprite_active_resource;
    if (n < sprite_resource_table[idx].count) {
        sprite_tile_scratch.pair.v = *(u64 *)&sprite_resource_table[idx].pairs[n];
        sprite_tile_scratch.value = sprite_resource_table[idx].values[n];
        draw((u8)a, (u8)b);
    }
}