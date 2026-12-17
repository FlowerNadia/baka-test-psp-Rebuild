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

M2C_UNK scePowerUnregisterCallback(s32);            /* extern */
extern M2C_UNK asset_io_manager;
extern volatile s32 asset_power_callback_id;

void asset_unregister_power_callback(void) {
    if (asset_power_callback_id != -1) {
        scePowerUnregisterCallback(M2C_FIELD(&asset_io_manager, s32 *, 0x64));
        asset_power_callback_id = -1;
    }
}
