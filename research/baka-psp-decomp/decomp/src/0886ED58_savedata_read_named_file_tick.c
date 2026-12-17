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

M2C_UNK savedata_read_file_tick(s32, M2C_UNK, M2C_UNK *, s32, s32, M2C_UNK *); /* extern */
extern M2C_UNK savedata_system_key;
extern M2C_UNK savedata_slots_key;
extern M2C_UNK system_data_filename;
extern M2C_UNK save_data_filename;

void savedata_read_named_file_tick(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 == 0) {
        savedata_read_file_tick(arg0, 1, &system_data_filename, arg2, arg3, &savedata_system_key);
        return;
    }
    savedata_read_file_tick(arg0, 1, &save_data_filename, arg2, arg3, &savedata_slots_key);
}
