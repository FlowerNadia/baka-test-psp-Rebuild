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

s32 setup_reveal_order_slot(u8);                              /* extern */
extern M2C_UNK setup_scene_state;

void setup_reveal_turn_order(void) {
    if (setup_reveal_order_slot(M2C_FIELD(&setup_scene_state, u8 *, 0x658)) != 0) {
        M2C_FIELD(&setup_scene_state, u8 *, 0x658) = (u8) (M2C_FIELD(&setup_scene_state, u8 *, 0x658) + 1);
    }
    if ((s32) M2C_FIELD(&setup_scene_state, u8 *, 0x658) >= (s32) M2C_FIELD(&setup_scene_state, u8 *, 0x37)) {
        M2C_FIELD(&setup_scene_state, s8 *, 0x64D) = 1;
        M2C_FIELD(&setup_scene_state, u8 *, 0x658) = 0U;
        M2C_FIELD(&setup_scene_state, s8 *, 0x650) = 0;
        M2C_FIELD(&setup_scene_state, s8 *, 0x64C) = 8;
    }
}
