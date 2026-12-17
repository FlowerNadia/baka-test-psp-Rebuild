typedef struct
{
  u8 pad[0x264];
  u16 count;
  u16 selected;
  u8 list[16];
  u8 reverse[16];
} ChoiceState;
extern ChoiceState dialogue_script_state;
extern void *func_08893124(void *, s32, u32);

void script_build_slot_lists(u16 mask)
{
  s32 i, n, c;
  dialogue_script_state.count = 0;
  dialogue_script_state.selected = 0;
  func_08893124(dialogue_script_state.list, 0, 16);
  func_08893124(dialogue_script_state.reverse, 0, 16);
  for (i = 3, n = 0; i < 7; i++)
  {
    if (mask & (1 << i))
    {
      dialogue_script_state.list[n++] = i;
      if (++dialogue_script_state.count == 1)
        dialogue_script_state.selected = i;
    }
  }
  c = dialogue_script_state.count;
  for (i = 0; i < c; i++)
    dialogue_script_state.reverse[i] = dialogue_script_state.list[(c - 1) - i];
}
