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

M2C_UNK asset_release_binding(M2C_UNK);                     /* extern */
s32 asset_poll_load_queue();                                /* extern */
extern M2C_UNK asset_file_state;

s32 asset_poll_read(void) {
    if (asset_poll_load_queue() != 0) {
        if ((s32) M2C_FIELD(&asset_file_state, u16 *, 0xC) >= 3) {
            asset_release_binding(3);
        }
        return 1;
    }
    return 0;
}
