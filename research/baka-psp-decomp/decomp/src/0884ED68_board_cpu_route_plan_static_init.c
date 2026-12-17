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
M2C_UNK board_cpu_route_plan_reset(M2C_UNK *);
M2C_UNK board_player_reset(M2C_UNK *);
M2C_UNK runtime_register_exit_node(M2C_UNK *);
M2C_UNK runtime_construct_array_without_cleanup(void *, M2C_UNK, M2C_UNK, M2C_UNK *);
extern M2C_UNK D_0895ACF8;
extern unsigned char board_cpu_route_plan;
extern M2C_UNK board_cpu_route_plan_player;
extern M2C_UNK board_route_chain_construct;
void board_cpu_route_plan_static_init(void)
{
  runtime_construct_array_without_cleanup((&board_cpu_route_plan) + 0x80, 0x18, 0x1564, &board_route_chain_construct);
  board_player_reset(&board_cpu_route_plan_player);
  board_cpu_route_plan_reset(&board_cpu_route_plan);
  runtime_register_exit_node(&D_0895ACF8);
}
