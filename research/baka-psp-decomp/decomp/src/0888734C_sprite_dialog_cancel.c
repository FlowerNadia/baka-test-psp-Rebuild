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

M2C_UNK sound_play_rotating_effect(M2C_UNK);                     /* extern */
s32 sprite_dialog_allows_choice(u8);                              /* extern */
extern M2C_UNK sprite_dialog_state;

s32 sprite_dialog_cancel(void) {
 if(!sprite_dialog_allows_choice(M2C_FIELD(&sprite_dialog_state,u8*,0x63)))goto notReady;
 if(!M2C_FIELD(&sprite_dialog_state,s32*,0x6C))goto noHandle;
 sound_play_rotating_effect(1);return 2;
notReady:return 1;
noHandle:return 0;
}