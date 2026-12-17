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

M2C_UNK media_playback_init(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK title_scene_state;

void title_start_intro(void) {
    media_playback_init((M2C_FIELD(&title_scene_state, u8 *, 0xB9) + 2) & 0xFFFF, 0x2008, 1, 0);
    M2C_FIELD(&title_scene_state, s8 *, 0xB4) = 2;
    M2C_FIELD(&title_scene_state, s8 *, 0xB5) = 0;
    M2C_FIELD(&title_scene_state, s8 *, 0xB6) = 1;
}
