#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
typedef struct
{
  s32 unk;
  u16 *pc;
  s32 u8;
  s8 active;
  s8 pad;
  s8 flag;
  s8 pad2;
  u8 more[0x2a7];
  s8 result;
} State;
extern State dialogue_script_state;
extern s32 scenario_session;
extern void dialogue_reset_sliding_label(s32);
extern s32 dialogue_render_label7(void *, s32);
extern s32 glyph_string_capped_length(void *, s32);
extern s32 script_valid_stat_index(s32);
extern void *script_lookup_text_with_hook(u16);
extern s32 msg_play_voice_if_enabled(s32);
void script_handle_label7(void);
void script_branch_stat_at_least(void);
s16 script_read_stat(s32 a);
s32 msg_play_voice_relative(s32 a)
{
  s32 new_var;
  s32 n = a & 65535;
  s32 b = *((u16 *) (((u8 *) (&dialogue_script_state)) + 0x18c));
  new_var = b;
  if (b >= 0xac3)
  {
    return 1;
  }
  if (n < 0xac3)
  {
    n = (n + new_var) & 65535;
  }
  return msg_play_voice_if_enabled(n);
}
