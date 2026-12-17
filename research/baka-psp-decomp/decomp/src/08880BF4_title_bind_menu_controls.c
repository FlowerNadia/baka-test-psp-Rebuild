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
extern M2C_UNK title_scene_state;
extern M2C_UNK title_menu_up;
extern M2C_UNK title_menu_down;
extern M2C_UNK title_menu_cancel;
extern M2C_UNK title_menu_confirm;

void title_bind_menu_controls(void) {
    input_map_clear(&title_scene_state);
    input_map_bind(&title_scene_state, 0x2000, 0, &title_menu_confirm);
    input_map_bind(&title_scene_state, 0x4000, 0, &title_menu_cancel);
    input_map_bind(&title_scene_state, 0x10, 1, &title_menu_up);
    input_map_bind(&title_scene_state, 0x40, 1, &title_menu_down);
}
