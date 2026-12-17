/* m2c draft; pspsnc-1.2.7503 -O2 -G0. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK render_vertex_state;
extern M2C_UNK text_block_tile_params;

void render_reset_tile_and_vertex_state(void) {
    memset(&text_block_tile_params, 0, 0x18);
    M2C_FIELD(&render_vertex_state, s16 *, 0xC) = 0;
    M2C_FIELD(&render_vertex_state, s32 *, 0x18) = 0;
    M2C_FIELD(&render_vertex_state, s32 *, 0x14) = 0;
    M2C_FIELD(&render_vertex_state, s32 *, 0x1C) = 0;
}
