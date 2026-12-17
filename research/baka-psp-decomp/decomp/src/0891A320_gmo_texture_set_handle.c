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
M2C_UNK gim_texture_release(s32);
s32 gim_texture_retain_or_clone(s32, s32);
void gmo_texture_set_handle(void *arg0, s32 arg1, s32 arg2)
{
  s32 temp_2;
  if (arg0 != NULL)
  {
    if (1)
    {
    }
    temp_2 = *((s32 *) (((s8 *) arg0) + 0x10));
    if (arg1 != temp_2)
    {
      gim_texture_release(temp_2);
      *((s32 *) (((s8 *) arg0) + 0x10)) = gim_texture_retain_or_clone(arg1, arg2);
    }
  }
}
