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
void adxstmf_enter_noop();
M2C_UNK adxstmf_leave_noop();
s32 adxstmf_query_sector_position(void *arg0, s32 *arg1)
{
  s32 var_17;
  adxstmf_enter_noop();
  var_17 = 0;
  adxstmf_enter_noop();
  if ((*((s32 *) (((s8 *) arg0) + 8))) != 0)
  {
    var_17 = *((s32 *) (((s8 *) arg0) + 0x5C));
  }
  adxstmf_leave_noop();
  *arg1 = var_17;
  adxstmf_leave_noop();
  return 1;
}
