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

M2C_UNK texture_upload_region(s32, s32);                    /* extern */
M2C_UNK memset(s32, M2C_UNK, M2C_UNK);       /* extern */
extern M2C_UNK sprite_resource_table;
extern s32 asset_shared_scratch;
extern M2C_UNK board_reaction_state;

void scene_op_clear_hidden_text(void) {
    if (M2C_FIELD(&board_reaction_state, s16 *, 0x14) == 0) {
        memset(asset_shared_scratch, 0, 0x2000);
        texture_upload_region(M2C_FIELD(&sprite_resource_table, s32 *, 0x3F0), asset_shared_scratch);
    }
    if (M2C_FIELD(&board_reaction_state, s16 *, 0x16) == 0) {
        memset(asset_shared_scratch + 0x2000, 0, 0x2000);
        texture_upload_region(M2C_FIELD(&sprite_resource_table, s32 *, 0x400), asset_shared_scratch + 0x2000);
    }
    M2C_FIELD(&board_reaction_state, s32 *, 0x44) = (s32) (M2C_FIELD(&board_reaction_state, s32 *, 0x44) + 2);
}
