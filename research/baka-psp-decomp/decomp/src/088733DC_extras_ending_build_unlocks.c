typedef struct
{
  u16 a;
  u16 b;
} Pair;
extern Pair extras_ending_launch_pairs[];
extern Pair extras_ending_unlocked_pairs[];
extern u8 system_save_live[];
typedef struct
{
  u8 pad[0x2DA];
  u8 percent;
  u8 pad2[3];
  u16 count;
} Result;
extern Result extras_menu_state;
extern s32 scenario_read_flag_test(u16, u16);
extern void extras_init_ending_controls(void);
void extras_ending_build_unlocks(void)
{
  u16 count = 0;
  u16 total;
  s32 i;
  total = 11;
  for (i = 0; i < total; i++)
  {
    extras_ending_unlocked_pairs[i].b = 65535;
    extras_ending_unlocked_pairs[i].a = 65535;
  }

  if (scenario_read_flag_test(extras_ending_launch_pairs[0].a, extras_ending_launch_pairs[0].b))
  {
    extras_ending_unlocked_pairs[0].a = extras_ending_launch_pairs[0].a;
    extras_ending_unlocked_pairs[0].b = extras_ending_launch_pairs[0].b;
    count = 1;
  }
  if (scenario_read_flag_test(extras_ending_launch_pairs[10].a, extras_ending_launch_pairs[10].b))
  {
    extras_ending_unlocked_pairs[10].a = extras_ending_launch_pairs[10].a;
    extras_ending_unlocked_pairs[10].b = extras_ending_launch_pairs[10].b;
    count++;
  }
  total = 2;
  i = 1;
  do
  {
    if (system_save_live[0x15D8 + ((u8) (i - 1))])
    {
      extras_ending_unlocked_pairs[i].a = extras_ending_launch_pairs[i].a;
      extras_ending_unlocked_pairs[i].b = extras_ending_launch_pairs[i].b;
      count++;
    }
    total++;
    i++;
  }
  while (i < 10);
  extras_menu_state.count = count;
  extras_menu_state.percent = (count * 100) / total;
  extras_init_ending_controls();
}
