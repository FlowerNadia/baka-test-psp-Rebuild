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

M2C_UNK input_map_init(M2C_UNK *);                   /* extern */
M2C_UNK runtime_register_exit_node(M2C_UNK *);                   /* extern */
extern M2C_UNK system_menu_work;
extern M2C_UNK sprite_dialog_state;
extern M2C_UNK D_0895B9F0;
extern M2C_UNK D_0895B9FC;

void dialog_init_input_maps(void) {
    input_map_init(&system_menu_work);
    runtime_register_exit_node(&D_0895B9F0);
    input_map_init(&sprite_dialog_state);
    runtime_register_exit_node(&D_0895B9FC);
}
