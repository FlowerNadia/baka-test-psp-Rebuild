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
M2C_UNK pspm_resampler_get_input_samples(s32);
void pspm_get_channel_input_samples(s32 arg0, s32 arg1)
{
  s8 *new_var;
  new_var = ((s8 *) (arg0 + (arg1 * 4))) + 4;
  pspm_resampler_get_input_samples(*((s32 *) new_var));
}
