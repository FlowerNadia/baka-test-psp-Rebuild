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

extern u8 setup_scene_state;

void setup_set_final_order_target(s32 arg0, s32 arg1) {
    s32 temp_4;
    s32 temp_6;
    s32 temp_7;
    s8 var_4;
 s32 value;
    void *temp_7_2;
    void *temp_7_3;

    temp_7 = arg0 & 0xFF;
    temp_6 = arg1 & 0xFF;
    if ((temp_7 < (s32) M2C_FIELD(&setup_scene_state, u8 *, 0x37)) && (temp_6 < (s32) M2C_FIELD(&setup_scene_state, u8 *, 0x37))) {
        value = (((temp_7 * 0x6E) - (M2C_FIELD(&setup_scene_state, u8 *, 0x37) * 0x37)) + 0x10A);
        temp_7_2 = (void *)((temp_6 * 2) + (u32)&setup_scene_state);
        M2C_FIELD(temp_7_2, s16 *, 0x66C) = value;
        temp_4 = M2C_FIELD(temp_7_2, s16 *, 0x66C) - M2C_FIELD(((temp_6 * 4) + (u32)&setup_scene_state), s16 *, 0x68C);
        temp_7_3 = (void *)(temp_6 + (u32)&setup_scene_state);
        M2C_FIELD(temp_7_3, s8 *, 0x668) = (s8) (temp_4 / 15);
        if (M2C_FIELD(temp_7_3, s8 *, 0x668) == 0) {
            var_4 = -1;
            if (temp_4 >= 0) {
                var_4 = 1;
            }
            M2C_FIELD(temp_7_3, s8 *, 0x668) = var_4;
        }
    }
}
