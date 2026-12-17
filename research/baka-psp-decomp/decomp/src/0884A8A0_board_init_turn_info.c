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
s8 party_count_valid(void *);
s8 exam_pick_next_subject(u8, u8);
extern char scenario_session;
extern M2C_UNK board_scene_state;
void board_init_turn_info(void)
{
  *((s8 *) (((s8 *) (&board_scene_state)) + 0x44)) = party_count_valid((&scenario_session) + 0xD9C);
  *((s8 *) (((s8 *) (&scenario_session)) + 0x2C)) = (s8) (*((u16 *) (((s8 *) (&scenario_session)) + 0xDA0)));
  *((u8 *) (((s8 *) (&board_scene_state)) + 0x48)) = (u8) (*((u8 *) (((s8 *) (&scenario_session)) + 0xDA2)));
  *((s8 *) (((s8 *) (&board_scene_state)) + 0x47)) = 0;
  *((u8 *) (((s8 *) (&board_scene_state)) + 0x49)) = (u8) (*((u8 *) (((s8 *) (&scenario_session)) + 0xDA3)));
  *((u8 *) (((s8 *) (&board_scene_state)) + 0x45)) = (u8) (*((u8 *) (((s8 *) (&scenario_session)) + 0x841)));
  *((s8 *) (((s8 *) (&board_scene_state)) + 0x4A)) = exam_pick_next_subject(*((u8 *) (((s8 *) (&scenario_session)) + 0xDA3)), *((u8 *) (((s8 *) (&scenario_session)) + 0x841)));
}
