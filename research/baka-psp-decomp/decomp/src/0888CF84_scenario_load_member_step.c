/* Hypothesis: integer byte address preserves offset-first operand order; pointer arithmetic canonicalizes base first. */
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
s32 asset_read_and_check_step(M2C_UNK, s32, u16, s32);
extern char scenario_sector_table;
s32 scenario_load_member_step(s32 arg0, s32 arg1)
{
  s32 temp_5;
  temp_5 = arg1 & 0xFFFF;
  if (temp_5 < 0x55)
  {
    return asset_read_and_check_step(1, arg0, *((u16 *) (((s8 *) ((temp_5 * 4) + (u32)(&scenario_sector_table))) + 2)), temp_5);
  }
  return 0;
}
