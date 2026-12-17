#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
M2C_UNK savedata_attach_media();
M2C_UNK savedata_set_game_and_slot_ids(s32);
M2C_UNK psp_utility_init_header(void *, M2C_UNK);
M2C_UNK libc_copy_bytes(void *, s32, M2C_UNK);
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);
M2C_UNK libc_copy_cstring_padded(void *, s32, M2C_UNK);
extern M2C_UNK savedata_work;
inline int inline_fn(s32 arg0)
{
  return arg0 == 0;
}

void savedata_prepare_secure_write(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
  void *temp_21;
  temp_21 = &savedata_work;
  temp_21 += 0x10;
  memset(temp_21, 0, 0x600);
  psp_utility_init_header(temp_21, 0x600);
  savedata_attach_media();
  savedata_set_game_and_slot_ids(arg1);
  if (inline_fn(arg2))
  {
    *((s32 *) (((s8 *) temp_21) + 0x30)) = 0xD;
    *((s32 *) (((s8 *) temp_21) + 0x5F0)) = arg0;
  }
  else
  {
    *((s32 *) (((s8 *) temp_21) + 0x30)) = 0x11;
    *((s32 *) (((s8 *) temp_21) + 0x5F0)) = arg0;
    *((s32 *) (((s8 *) temp_21) + 0x38)) = 1;
  }
  libc_copy_bytes(temp_21 - (-0x5DC), arg6, 0x10);
  libc_copy_cstring_padded(temp_21 - (-0x64), arg3, 0xC);
  *((s8 *) (((s8 *) temp_21) + 0x70)) = 0;
  *((s32 *) (((s8 *) temp_21) + 0x74)) = arg4;
  *((s32 *) (((s8 *) temp_21) + 0x78)) = arg5;
  *((s32 *) (((s8 *) temp_21) + 0x7C)) = arg5;
}
