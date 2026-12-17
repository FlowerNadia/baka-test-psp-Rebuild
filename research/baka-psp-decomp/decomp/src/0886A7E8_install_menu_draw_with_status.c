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

M2C_UNK install_menu_status_draw_noop(u8, s32);                     /* extern */
M2C_UNK install_menu_draw_backdrop_and_prompt();                            /* extern */
s32 gamedata_install_get_field_55c();                                /* extern */
extern void *install_menu_work_ptr;

void install_menu_draw_with_status(void) {
    s32 temp_16;

    temp_16 = gamedata_install_get_field_55c();
    install_menu_draw_backdrop_and_prompt();
    install_menu_status_draw_noop(M2C_FIELD(install_menu_work_ptr, u8 *, 4), temp_16 & 0xFF);
}
