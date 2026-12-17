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
s32 board_route_chain_first_direction(void *, u8);
s32 board_cpu_route_first_direction(void *arg0)
{
  u8 temp_5;
  temp_5 = *((u8 *) (((s8 *) arg0) + 6));
  if (temp_5 == 0)
  {
    return -2;
  }
  return board_route_chain_first_direction(arg0 - -0x80, temp_5);
}
