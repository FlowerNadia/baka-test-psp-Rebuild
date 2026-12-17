/* identical to script_branch_current_id (matched), with its names changed by decompdecomp */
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
void *script_lookup_text_with_hook(u16);
s32 script_stat_is_nonzero(u16);
extern M2C_UNK dialogue_script_state;
void script_branch_stat_nonzero(void)
{
  *((s8 *) (((s8 *) (&dialogue_script_state)) + 0xC)) = 1;
  *((s8 *) (((s8 *) (&dialogue_script_state)) + 0xE)) = 0;
  if (script_stat_is_nonzero(*((u16 *) (((s8 *) (*((void **) (((s8 *) (&dialogue_script_state)) + 4)))) + 2))) != 0)
  {
    *((void **) (((s8 *) (&dialogue_script_state)) + 4)) = script_lookup_text_with_hook(*((u16 *) (((s8 *) (*((void **) (((s8 *) (&dialogue_script_state)) + 4)))) + 4)));
    return;
  }
  *((void **) (((s8 *) (&dialogue_script_state)) + 4)) = (void *) ((*((void **) (((s8 *) (&dialogue_script_state)) + 4))) - -6);
}
