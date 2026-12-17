#define F(off,T) (*(T*)((u8*)&board_scene_state+(off)))
typedef struct
{
  u8 pad[0x1c];
  u8 state;
  u8 p1[6];
  u8 pos;
  u8 count;
  u8 p2[0x2b];
  s32 a;
  s32 b;
  u8 p3[0xe8];
} State;
extern State board_scene_state;
extern u8 board_player_table[];
extern s32 (*pad_api[])(s32);
extern void *items_get_or_default(void *, s32);
extern s32 board_collect_entity_neighbors(void *);
extern s32 board_player_has_any_flags(void *, s32);
extern s32 board_choose_exit_step(s32);
extern s32 board_player_step_movement(void *);
extern s32 board_finish_voice_if_ready(void);
extern s32 board_map_view_tick(s32);
extern s32 board_player_is_on_checkpoint(void *);
extern s32 board_player_has_completed_lap(void *);
extern s32 board_should_warp(s32);
extern s32 board_collect_checkpoint_step(s32);
extern s32 board_award_lap_bonus_step(s32);
extern s32 board_warp_player_step(s32);
extern void board_begin_route_choice(s32, s32);
extern void board_play_voice_unless_skipping(s32, u8);
extern void board_player_take_exit(void *, s32);
extern void board_player_set_visual_state(void *, s32);
extern void sound_play_rotating_effect(s32);
extern void board_play_step_voice(s32, void *, u8);
extern void board_motion_set_pixel_xy(void *, s16, s16);
s32 board_move_steps_tick(u8 id)
{
  void *p = items_get_or_default(board_player_table, id);
  s32 r;
  u8 new_var;
  s32 i;
  pad_api[4](0);
  switch (board_scene_state.state)
  {
    case 0:
      board_begin_route_choice(board_scene_state.b, id);
      if ((board_collect_entity_neighbors(p) >= 2) && (board_player_has_any_flags(p, 16) == 0))
    {
      board_play_voice_unless_skipping(0x27, ((u8 *) items_get_or_default(board_player_table, id))[9]);
    }
      board_scene_state.state = 1;
      break;

    case 1:
      if (pad_api[4](0) & 0x1000)
    {
      board_scene_state.state = 5;
    }
    else
    {
      r = board_choose_exit_step(board_scene_state.b);
      if (r < 4)
      {
        board_player_take_exit(p, r);
        board_scene_state.state = 2;
      }
    }
      break;

    case 2:
      if (board_finish_voice_if_ready())
    {
      board_scene_state.state = 3;
    }
      break;

    case 3:
      if (pad_api[5](0) & 0x200)
    {
      for (i = 0; i < 2; i++)
      {
        r = board_player_step_movement(p);
        if (r)
        {
          goto advance;
        }
      }

    }
    else
    {
      r = board_player_step_movement(p);
    }
      new_var = id;
      if (r)
    {
advance:
      sound_play_rotating_effect(9);
      if (board_scene_state.pos == (board_scene_state.count - 1))
      {
        board_player_set_visual_state(p, 0);
      }
      board_scene_state.pos++;
      board_play_step_voice(board_scene_state.a, items_get_or_default(board_player_table, new_var), (u8) ((board_scene_state.count - board_scene_state.pos) + 1));
      board_scene_state.state = 4;
    }
      board_motion_set_pixel_xy(((u8 *) (&board_scene_state)) + 0xa8, (s16) (((s32) (*((f32 *) (((u8 *) p) + 20)))) - 176), (s16) (((s32) (*((f32 *) (((u8 *) p) + 24)))) - 6));
      break;

    case 4:
      if (board_finish_voice_if_ready())
    {
      board_scene_state.state = 6;
    }
      break;

    case 5:
      if (board_map_view_tick(0) == 2)
    {
      board_scene_state.state = 1;
    }
      break;

    case 6:
      if (board_player_is_on_checkpoint(p))
    {
      if (board_collect_checkpoint_step(id))
      {
        goto done8;
      }
    }
    else
      if (board_player_has_completed_lap(p))
    {
      if (board_award_lap_bonus_step(id))
      {
        goto done8;
      }
    }
    else
      if (board_should_warp(id))
    {
      board_play_voice_unless_skipping(0x31, ((u8 *) p)[9]);
      board_scene_state.state = 7;
    }
    else
    {
      done8:
      board_scene_state.state = 8;

    }
      break;

    case 7:
      if (board_warp_player_step(id))
    {
      board_scene_state.state = 8;
    }
      break;

    default:
      if (board_scene_state.pos >= board_scene_state.count)
    {
      board_scene_state.pos = 0;
      board_scene_state.count = 0;
      board_scene_state.state = 0;
      board_player_set_visual_state(p, 0);
      return 1;
    }
      board_scene_state.state = 0;
      break;

  }

  return 0;
}
