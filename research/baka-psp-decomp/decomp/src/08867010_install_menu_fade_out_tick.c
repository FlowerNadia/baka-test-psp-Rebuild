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

M2C_UNK install_resume_bindings(M2C_UNK);                     /* extern */
extern M2C_UNK fade_api;
extern void *install_menu_work_ptr;

void install_menu_fade_out_tick(void) {
    if (M2C_FIELD(&fade_api, s32 (**)(M2C_UNK, M2C_UNK), 0x24)(8, M2C_FIELD(&fade_api, s32 (**)(M2C_UNK, M2C_UNK), 0x24)) != 0) {
        install_resume_bindings(0);
        M2C_FIELD(install_menu_work_ptr, s8 *, 4) = 6;
        M2C_FIELD(install_menu_work_ptr, s8 *, 5) = 0;
    }
}
