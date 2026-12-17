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

M2C_UNK dialogue_sprites_noop();                            /* extern */
M2C_UNK sprite_set_active_resource(M2C_UNK);                     /* extern */
M2C_UNK sprite_anim_reset_counter(M2C_UNK);                     /* extern */

void dialogue_draw_slot_sprites(void) {
    sprite_set_active_resource(6);
    sprite_anim_reset_counter(0);
    sprite_anim_reset_counter(1);
    sprite_anim_reset_counter(2);
    sprite_anim_reset_counter(3);
    sprite_anim_reset_counter(4);
    sprite_anim_reset_counter(5);
    sprite_anim_reset_counter(6);
    sprite_anim_reset_counter(7);
    sprite_anim_reset_counter(8);
    sprite_anim_reset_counter(9);
    sprite_anim_reset_counter(0xA);
    sprite_anim_reset_counter(0xB);
    sprite_anim_reset_counter(0xC);
    sprite_anim_reset_counter(0xD);
    dialogue_sprites_noop();
}
