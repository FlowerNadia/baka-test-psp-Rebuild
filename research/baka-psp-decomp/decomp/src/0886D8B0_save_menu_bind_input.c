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

M2C_UNK input_map_clear(M2C_UNK *);                   /* extern */
M2C_UNK input_map_bind(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
extern M2C_UNK save_menu_input_bindings;
extern M2C_UNK save_menu_input_confirm;
extern M2C_UNK save_menu_input_cancel;
extern M2C_UNK save_menu_move_up;
extern M2C_UNK save_menu_move_down;
extern M2C_UNK save_menu_move_left;
extern M2C_UNK save_menu_move_right;
extern M2C_UNK save_menu_previous_page;
extern M2C_UNK save_menu_next_page;

void save_menu_bind_input(void) {
    input_map_clear(&save_menu_input_bindings);
    input_map_bind(&save_menu_input_bindings, 0x2000, 0, &save_menu_input_confirm);
    input_map_bind(&save_menu_input_bindings, 0x4000, 0, &save_menu_input_cancel);
    input_map_bind(&save_menu_input_bindings, 0x10, 1, &save_menu_move_up);
    input_map_bind(&save_menu_input_bindings, 0x40, 1, &save_menu_move_down);
    input_map_bind(&save_menu_input_bindings, 0x80, 1, &save_menu_move_left);
    input_map_bind(&save_menu_input_bindings, 0x20, 1, &save_menu_move_right);
    input_map_bind(&save_menu_input_bindings, 0x100, 1, &save_menu_previous_page);
    input_map_bind(&save_menu_input_bindings, 0x200, 1, &save_menu_next_page);
}
