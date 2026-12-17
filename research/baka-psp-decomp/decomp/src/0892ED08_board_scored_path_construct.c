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
M2C_UNK board_path_reset(void *);
M2C_UNK board_scored_path_reset(void *);
M2C_UNK board_player_reset(void *);
extern volatile short board_path_vtable;
extern M2C_UNK board_scored_path_vtable;
void *board_scored_path_construct(void *arg0)
{
  *((M2C_UNK **) (((s8 *) arg0) + 0x40C)) = &board_path_vtable;
  board_path_reset(arg0);
  *((M2C_UNK **) (((s8 *) arg0) + 0x40C)) = &board_scored_path_vtable;
  board_player_reset(arg0 - -0x414);
  board_scored_path_reset(arg0);
  return arg0;
}
