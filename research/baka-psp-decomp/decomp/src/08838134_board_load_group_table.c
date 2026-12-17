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

s32 resource_get_slice_ptr(s32);                             /* extern */
M2C_UNK libc_copy_bytes(M2C_UNK *, s32, M2C_UNK);     /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK board_group_records;
extern M2C_UNK scenario_session;

void board_load_group_table(void) {
    memset(&board_group_records, 0, 0x80);
    libc_copy_bytes(&board_group_records, resource_get_slice_ptr((M2C_FIELD(&scenario_session, u8 *, 0x2C) + 0xC) & 0xFF) + 0x10, 0x80);
}
