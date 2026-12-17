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
extern s8 snapshot_skip_next_capture;
extern M2C_UNK snapshot_last_indices;
extern M2C_UNK snapshot_menu_state;
extern M2C_UNK snapshot_staging_buffer;
extern M2C_UNK snapshot_slot_banks;
extern M2C_UNK text_capture_state;
extern M2C_UNK snapshot_preview_banks;

void snapshot_reset_all(void) {
    memset(&snapshot_menu_state, 0, 0x3C);
    memset(&snapshot_staging_buffer, 0, 0xE00);
    memset(&snapshot_slot_banks, 0, 0x7000);
    memset(&text_capture_state, 0, 0x120);
    memset(&snapshot_preview_banks, 0, 0x900);
    snapshot_skip_next_capture = 0;
    M2C_FIELD(&snapshot_last_indices, s32 *, 0) = 0;
    M2C_FIELD(&snapshot_last_indices, s32 *, 4) = -1;
}
