/* S = state (dialogue_script_state), H = session (scenario_session).
 * msg_speed_table is dialogue_speed_table. Global data uses the target assembly symbols.
 * 088050A0, PSP Allegrex. Script operands occupy whole little-endian u16 words. */
typedef enum ScriptOpcode {
  OP_END = 0xFFFF,
  OP_NEWLINE = 0xFFFE,
  OP_WAIT_ADVANCE = 0xFFFD,
  OP_CLEAR_PAGE = 0xFFFC,
  OP_WAIT_PAGE = 0xFFFB,
  OP_CALLBACK_SOUND = 0xFFFA,
  OP_TRANSITION_8 = 0xFFF9,
  OP_TRANSITION_9 = 0xFFF8,
  OP_STOP_TRACKS = 0xFFF7,
  OP_TRANSITION_11 = 0xFFF6,
  OP_TRANSITION_12 = 0xFFF5,
  OP_DELAY = 0xFFF4,
  OP_WAIT_VOICE = 0xFFF3,
  OP_LOCK_INPUT = 0xFFF2,
  OP_UNLOCK_INPUT = 0xFFF1,
  OP_MESSAGE = 0xFFF0,
  OP_TRANSFER = 0xFFEF,
  OP_FADE_IN = 0xFFEE,
  OP_FADE_OUT = 0xFFED,
  OP_START_MEDIA = 0xFFEC,
  OP_IF_STAT = 0xFFEB,
  OP_IF_NO_STAT = 0xFFEA,
  OP_SKIP_E9 = 0xFFE9,
  OP_SKIP_E8 = 0xFFE8,
  OP_ADD_STAT = 0xFFE5,
  OP_IF_MIN_STAT = 0xFFE4,
  OP_IF_COMPARE_STATS = 0xFFE3,
  OP_RANDOM_JUMP = 0xFFE2,
  OP_IF_SESSION_ID = 0xFFE1,
  OP_WAIT_COUNTER = 0xFFDF,
  OP_IF = 0xFFDE,
  OP_ELSE_IF = 0xFFDD,
  OP_ELSE = 0xFFDC,
  OP_END_IF = 0xFFDB,
  OP_WAIT_VOICE_CONFIRM = 0xFFDA,
  OP_SESSION_MODE = 0xFFD9,
  OP_SET_C74 = 0xFFC7,
  OP_EFFECT_0 = 0xFFC6,
  OP_EFFECT_1 = 0xFFC5,
  OP_EFFECT_2 = 0xFFC4,
  OP_EFFECT_3 = 0xFFC3,
  OP_SLOT_ONE = 0xFFC2,
  OP_SLOT_ONE_END = 0xFFC1,
  OP_SEEK_EFFECT = 0xFFC0,
  OP_WAIT_EFFECT = 0xFFBF,
  OP_SET_ATTRLL_KINDS = 0xFFBE,
  OP_CLEAR_ALL_KINDS = 0xFFBD,
  OP_SET_KIND = 0xFFBC,
  OP_CLEAR_KIND = 0xFFBB,
  OP_START_RAMP = 0xFFBA,
  OP_END_RAMP = 0xFFB9,
  OP_START_CALLBACK = 0xFFB8,
  OP_END_CALLBACK = 0xFFB7,
  OP_INIT_SLOT_MODE = 0xFFB6,
  OP_SLOT_MODE = 0xFFB5,
  OP_SLOT_FLAG = 0xFFB4,
  OP_SET_SELECTOR = 0xFFB3,
  OP_INIT_EFFECT_4 = 0xFFB2,
  OP_END_EFFECT_4 = 0xFFB1,
  OP_SEEK_VALUE = 0xFFB0,
  OP_INIT_PRESET = 0xFFAF,
  OP_WAIT_PRESET = 0xFFAE,
  OP_INIT_BLEND = 0xFFAD,
  OP_END_BLEND = 0xFFAC,
  OP_END_MODE_TWO = 0xFFAB,
  OP_SELECT_SLOT_ONE = 0xFF97,
  OP_WAIT_AUDIO = 0xFF96,
  OP_SET_PAIR = 0xFF95,
  OP_TILE_SIZE = 0xFF94,
  OP_SKIP_93 = 0xFF93,
  OP_REPLAY_SKIP_BEGIN = 0xFF90,
  OP_REPLAY_SKIP_END = 0xFF8F,
  OP_START_RESOURCE = 0xFF8E,
  OP_WAIT_RESOURCE = 0xFF8D,
  OP_SHORT_CAPTION = 0xFF8C,
  OP_PUSH_LABEL = 0xFF8B,
  OP_POP_JUMP = 0xFF8A,
  OP_DISCARD_LABEL = 0xFF89,
  OP_SKIP_88 = 0xFF88,
  OP_WEIGHTED_JUMP = 0xFF87,
  OP_JUMP = 0xFF7F,
  OP_IF_GLOBAL = 0xFF7E,
  OP_IF_LOCAL = 0xFF7D,
  OP_IF_NOT_GLOBAL = 0xFF7C,
  OP_IF_NOT_LOCAL = 0xFF7B,
  OP_IF_ALL_GLOBAL = 0xFF7A,
  OP_IF_ALL_LOCAL = 0xFF79,
  OP_IF_CURRENT = 0xFF78,
  OP_IF_OTHER = 0xFF77,
  OP_SET_GLOBAL = 0xFF74,
  OP_SET_LOCAL = 0xFF73,
  OP_CLEAR_GLOBAL = 0xFF72,
  OP_CLEAR_LOCAL = 0xFF71,
  OP_SET_ATTR = 0xFF70,
  OP_TEXT_STYLE = 0xFF6F,
  OP_WAIT_OR_DELAY = 0xFF6E,
  OP_TRACK_A = 0xFF6A,
  OP_AUDIO_CUE = 0xFF69,
  OP_VOICE = 0xFF68,
  OP_TRACK_B = 0xFF67,
  OP_SOUND = 0xFF66,
  OP_CHOICE = 0xFF5F,
  OP_SHUFFLED_CHOICE = 0xFF5E,
  OP_IF_TEST = 0xFF55,
  OP_SET_CURRENT_THREE = 0xFF4F,
  OP_IF_RANK = 0xFF4E,
  OP_MARK_BEGIN = 0xFF4D,
  OP_MARK_END = 0xFF4C,
  OP_REGISTER = 0xFF4A,
  OP_LOAD_OVERLAY = 0xFF49,
  OP_SHOW_OVERLAY = 0xFF48,
  OP_HIDE_OVERLAY = 0xFF47,
  OP_SET_SELECTOR_B = 0xFF43,
  OP_BOX_CAPTION = 0xFF42,
  OP_WAIT_CAPTION = 0xFF41,
  OP_IF_HIGHEST = 0xFF40,
  OP_INIT_LEVEL = 0xFF3F,
  OP_LEVEL = 0xFF3E,
  OP_INIT_OVERLAY_B = 0xFF39,
  OP_END_OVERLAY_B = 0xFF38,
  OP_SELECT_KIND = 0xFF37,
  OP_STACK_MODE = 0xFF36,
  OP_STACK_STEP = 0xFF35,
  OP_RESET_SLOTS = 0xFF34,
  OP_LOAD_SLOT = 0xFF33,
  OP_STEP_SLOTS = 0xFF32,
  OP_SLOT_MASK = 0xFF31,
  OP_EFFECT_MODE = 0xFF30,
  OP_SUPPRESS_CHOICE_HOOK = 0xFF2F,
  OP_PREPARE_NINE = 0xFF2E,
  OP_FADE_NINE_IN = 0xFF2D,
  OP_FADE_NINE_OUT = 0xFF2C,
  OP_SKIP_2B = 0xFF2B,
  OP_SKIP_2A = 0xFF2A,
  OP_ACTION_SLOT = 0xFF29,
  OP_ACTION_ID = 0xFF28,
  OP_WAIT_ACTIONS = 0xFF27,
  OP_HIGHLIGHT = 0xFF20,
  OP_POSITION = 0xFF1F,
  OP_RGB = 0xFF1E,
  OP_SLOT_PARAM = 0xFF1D,
  OP_SLOT_PAIR_A = 0xFF1C,
  OP_SLOT_PAIR_B = 0xFF1B,
  OP_MOVE = 0xFF1A,
  OP_TIMED_RGB = 0xFF19,
  OP_TIMED_PARAM = 0xFF18,
  OP_MOTION = 0xFF17,
  OP_WAIT_SLOTS = 0xFF16,
  OP_STALL_0F = 0xFF0F,
  OP_INDEX_JUMP = 0xFF0E,
  OP_STALL_0D = 0xFF0D,
  OP_SKIP_0C = 0xFF0C,
  OP_SKIP_0B = 0xFF0B,
  OP_SKIP_0A = 0xFF0A,
  OP_SKIP_09 = 0xFF09,
  OP_SKIP_08 = 0xFF08,
  OP_SKIP_07 = 0xFF07,
} ScriptOpcode;
typedef struct ScriptIndexHeader {
  u32 messageOffset, messageCount, choiceOffset, choiceCount;
} ScriptIndexHeader;

/* Unused fields are padded to their observed PSP offsets. */
typedef struct DialogueScriptState {
  u8 *base;
  u16 *pc; /* +04. Points at the command until it completes. */
  u16 ticks;
  u8 attr;
  u8 style;
  u8 runAgain;
  s8 revealState;
  u8 fast;
  u8 inputLock;
  char pad16[1];
  s8 delay;
  u8 choosing;
  char pad19[1];
  u8 started;
  u8 replaySkip, pad22;
  u8 mediaActive;
  s16 autoTimer;
  u16 glyph;
  char pad28[36];
  u32 buttons;
  char pad68[176];
  u8 choicePhase;
  char pad245[143];
  u16 voice;
  u8 speaker;
  char pad391[4];
  u8 voiceGate;
  u16 voiceBase;
  char pad398[42];
  s16 target;
  s16 step;
  char pad444[20];
  u8 presetActive;
  char pad465[75];
  u8 tickFlag;
  char pad541[6];
  u8 textActive;
  char pad548[500];
  u8 soundEnabled;
  u8 soundAllowed;
  char pad1050[2];
  u8 suppressHook;
  char pad1053[3];
  u8 selectedKind; /* +420, FF37 */
  u8 kindValue;
  char pad1058[22];
  s32 glyphCounter;
  char pad1084[0x93C - 1084];
  ScriptIndexHeader index;
  u32 *messageOffsets;
  u32 (*choiceBlocks)[8];
  char pad2388[0xC5C - 0x954];
  u8 mediaTimer;
  char pad3165[3];
  u8 read;
  u8 previousRead;
  char pad3170[2];
  u8 col;
  u8 row;
  u8 columns;
  u8 rows;
  char pad3176[3];
  u8 resumed;
  s32 effectLevel;
  char pad3184[6];
  u16 nextScenario;
  char pad3192[2];
  u8 fadeRequired;
  char pad3195[13];
  ScriptIndexHeader *indexHeader;
  u32 *labelOffsets;
  char pad3216[8];
  void *page;
  char pad3228[20];
  void *stackPages[3];
} DialogueScriptState;
extern DialogueScriptState script_state;
typedef struct ScenarioSession {
  s32 scenario;
  char pad4[12];
  u16 sequence;
  u8 currentId;
  char pad19[73];
  u16 message;
  char pad94[2];
  u16 historyAux;
  char pad98[62];
  u16 trackA[2], trackB[2];
  char pad168[4];
  u16 voice;
  u8 speaker;
  u8 sessionId;
  char pad176[18];
  u8 stopForced;
  char pad195[1];
  u8 kinds[7];
  char pad203[49];
  u8 modeFC;
  char pad253[7];
  u8 runWidths[8], runHeights[8];
  u8 runStarts[8];
  char pad284[40];
  u8 stackMode;
  char pad325[1];
  u8 stackSlot;
  u8 stackCount;
  u16 scroll;
} ScenarioSession;
extern ScenarioSession scenario_session;
typedef struct TextSettings {
  char pad0[5617];
  u8 playedFirst;
  char pad5618[7];
  u8 speed;
} TextSettings;
extern TextSettings game_system_data;
typedef struct ScenarioMode {
  char pad0[12];
  u16 mode;
} ScenarioMode;
extern ScenarioMode game_runtime_flags;

void msg_history_append(s32, s32, s32);
void msg_clear_page(s32);
void msg_clear_speaker(s32);
u16 *script_lookup_text_with_hook(s32);
void script_set_state_and_advance(s32, s32);
void dialogue_set_all_slot_kinds(s32, s32);
u16 *script_resolve_flag_branch(u16 *);
void script_apply_flag_command(void);
s32 script_run_fade_command(s32, s32, s32);
s32 msg_fade_in_step(s32);
s32 msg_fade_out_step(s32);
void script_finish_scenario(void);
void msg_finish_advance(s32);
s32 msg_voice_wait_ready(s32);
u16 script_resolve_track_a(s32);
u16 script_resolve_track_b(s32, s32);
void text_render_tick(void);
s32 screen_effect_start(s32, s32, s32);
s32 screen_effect_step(s32);
void script_set_fade_draw_mode(s32);
s32 scenario_start_grid_effect_step(s32, s32);
s32 scenario_stop_grid_effect_step(s32);
void dialogue_flush_page(void *, s32, s32);
void dialogue_clear_page(void *, s32);
s32 dialogue_render_label_slot(u16 *, s32, s32);
void dialogue_set_tile_run_size(s32, s32, s32, s32, s32);
s32 scenario_use_alternate_menu_params(void);
void scenario_save_for_snapshot_menu(s32);
void script_op_effect_begin(s32, s32, s32);
s32 script_op_effect_wait_end(s32, s32);
void dialogue_reset_slots(void);
s32 script_op_slot_prepare(s32, s32, s32);
s32 script_op_slots_apply_duration(s32, s32, s32);
void func_0880CA28(s32);
s32 script_op_select_effect_preset(s32);
void choice_tick(void);
void choice_build_text_rows(s32, s32, s32, s32);
s32 scenario_step_noise_level(s32, s32);
u16 script_eval_branch_conditions(u16 *, u16 *);
void script_if(void);
void script_else_if(void);
void script_else(void);
void script_end_if(void);
void particles_start_preset(s32, s32, s32, s32);
s32 particles_fade_out_step(s32, s32);
void unused_noop_g(void);
void script_jump_by_session_index(void);
void unused_noop_h(void);
s32 scenario_set_shake_preset_step(s32, s32);
s32 msg_wait_timer_tick(s32);
s32 script_op_move_toward_target(s32, s32);
s32 script_op_wait_countdown_or_input(s32);
s32 script_op_load_slot1(s32, s32, s32, s32, s32);
s32 script_op_slot1_wait_reset(s32);
void dialogue_reset_after_scenario(void);
s32 script_transition_track_a_step(s32);
s32 script_op_play_cue(s32, s32);
void msg_play_voice_relative(s32);
s32 script_transition_track_b_step(s32, s32);
s32 script_play_sound_effect(s32);
void script_branch_on_session_id(void);
void script_wait_counter_or_confirm(void);
void script_branch_stat_nonzero(void);
void script_branch_stat_zero(void);
void script_branch_current_id(void);
void script_branch_other_id(void);
void script_add_stat(s32, s32);
void script_branch_stat_at_least(void);
void script_branch_stat_ge_stat(void);
void script_random_jump(void);
void script_weighted_jump(void);
void script_skip_two_words(void);
void script_select_by_three_flags(s32);
void func_08813FC4(void);
void func_08814074(void);
void func_088140A8(void);
void script_branch_stat_rank(void);
void script_push_label_command(void);
void script_pop_jump(void);
void script_discard_label(void);
void script_begin_replay_skip(void);
void script_end_replay_skip(void);
void script_register_command(void);
void script_op_media_start(void);
void script_op_media_wait(void);
void script_handle_label7(void);
void script_handle_boxed_label21(void);
void script_wait_center_caption(void);
void script_cmd_image_load(void);
void script_cmd_image_wait_load(void);
void script_op_image_wait_ready(void);
void script_op_set_secondary_selector(void);
void script_branch_highest_stat(void);
void script_op_start_wave_texture(void);
void script_op_fade_wave_texture(void);
void script_op_image2_load(void);
void script_op_image2_wait_ready(void);
void script_op_ff37_select_kind(void);
void script_set_message_stack_mode(void);
void script_step_message_stack(void);
void func_08815154(void);
void script_op_image2_upload(void);
void script_op_stagger_in(void);
void script_op_stagger_out(void);
void script_op_advance_yield_ff2b(void);
void script_op_advance_yield_ff2a(void);
void func_088154F0(void);
void func_08815550(void);
void func_088155B0(void);
void script_highlight_slot(void);
void func_088156C0(void);
void script_set_rgb_command(void);
void script_cmd_slots_set_mode(void);
void script_cmd_slots_set_rgb(void);
void script_cmd_slots_set_offset(void);
void func_088158BC(void);
void script_timed_rgb_command(void);
void script_cmd_slots_start_move(void);
void func_08815A04(void);
void script_wait_slots_idle(void);
void msg_restore_auto_mode(void);
s8 msg_check_read_skip(void);
u8 msg_poll_reveal_input(void);
void msg_reset_advance(u8, u8);
s32 msg_poll_advance(void);
s32 msg_scaled_step(s32);
u16 msg_scale_transition_step(u16, float);
void msg_step_hold_to_hide(s32);
void event_hook_dispatch(s32, s32);
void slot_set_speaker(s32);
s32 slot_get_speaker(void);
s32 slot_find_character(s32);
void slot_set_speaker_for_character(s32);
void slot_set_kind(s32, s32, s32);
void slot_set_alpha(s32, s32, float);
void slot_apply_anim(s32);
void slot_set_anim_mode(s32, s32);
void slot_set_target_anim_mode(s32, s32);
void slot_set_speech_mode(s32, s32);
void slots_set_text_speech_flag(s32);
void sound_play_rotating_effect(u16);
void text_capture_reset(void);
void text_capture_next_row(void);
void snapshot_store_slot(s32, s32, s32);
void text_wrap_cursor(u8 *, u8 *, s32, s32);
void text_set_reveal_counter(s32);
void media_playback_init(s32, s32, s32, s32);
s32 audio_transition_both_to_sentinel(s32);
extern u8 msg_speed_table[];
typedef struct ScriptCallbacks {
  s32 (*pad[2])(s32);
  s32 (*call8)(s32);
  s32 (*padC)(s32);
  s32 (*call10)(s32);
} ScriptCallbacks;
extern ScriptCallbacks fade_api;
extern s32 (*script_level_step_callbacks[])(s32);
extern s32 (*script_voice_callbacks[])(s32);

#define state script_state
#define session scenario_session
static inline void set_slot_kind(u8 slot, u8 kind) {
  if (slot < 7 && kind < 6) {
    session.kinds[slot] = kind;
    slot_set_kind(slot, kind, 0);
  }
}
static inline void store_track_cache(u16 *track, u16 id, s32 limit) {
  track[0] = id;
  if (id < limit) {
    track[1] = id;
  }
}
static inline s32 is_positive(s32 n) { return n > 0; }
static inline u16 sequence_position(s32 n) { return n % 8; }
typedef s32 (*ScriptFn)(s32);

/* The switch uses the raw word. SNC subtracts 0xFF07 and bounds-checks
 * the 249-entry table at 089305A8. A handler may leave PC unchanged.
 * Returns 0 on yield, 1 on transfer, 2 at end, 3 on forced stop. */
s32 script_run_tick(s32 mode) {
  /* Also used for the out length of a variable-size comparison. */
  u16 operand;
  u16 statCommands;
  s32 value;
  ScriptFn callback;
  s32 effectIndex;
  s32 forced;
  s32 nameWords, nameBytes, destinationIndex;
  void *page;
  s32 argument;
  s32 position;
  s32 lockTest;
  s32 oldTicks;
  s32 oldScroll;
  s32 elapsed;
  s32 target;
  s32 scroll;
  s32 sessionMode;
  s32 voiceArg;
  s32 newVoice;
  ScriptOpcode opcode;
  s32 mediaId;
  u16 sequence;
  s32 runIndex;
  u16 glyph;
  s32 nextSlot;
  s32 count;
  u8 soundFlag;
  u16 *message;
  u16 *soundCmd;
  u16 *afterLock;

  forced = mode & 0xFF;
  statCommands = 0;
  state.tickFlag = 0;
  msg_step_hold_to_hide(0x10);
  if (state.choosing == 1) {
    state.textActive = 0;
    if (state.choicePhase == 1) {
      msg_step_hold_to_hide(0x10);
    }
    msg_restore_auto_mode();
    choice_tick();
    if (forced != 0) {
      state.ticks = 0U;
      msg_reset_advance(1, 1);
      return 3U;
    }

    return 0U;
  }
  state.fast = msg_check_read_skip();
  if ((operand = msg_poll_reveal_input()) != 0 || msg_speed_table[game_system_data.speed * 2] == 0) {
    state.delay = 0;
    state.fast = 1;
  }
  if (operand == 2) {
    state.fast = 1;
  }
  state.revealState = 0;
  if (forced != 0) {
    state.fast = 1;
    if (state.read == 0 || session.stopForced != 0) {
      state.ticks = 0;
      msg_reset_advance(1, 1);
      return 3;
    }
  }
  {
  fetch:
    state.runAgain = 0U;
    state.textActive = 0;
    opcode = state.pc[0];
    switch ((u32)opcode) {
    case OP_END:
      /* End via 08804A60, return 2. In mode 2 with H+10 in 1..72 and not divisible by 8, request
       * ID+1 and return 1 instead. */
      sequence = game_runtime_flags.mode;
      if (sequence == 2) {
        sequence = session.sequence;
        if ((s32)sequence > 0) {
          if ((s32)sequence < 0x49) {
            sequence -= 1;
            position = sequence_position((u16)sequence);
            if (position < 7) {
              event_hook_dispatch(3, session.scenario & 0xFFFF);
              state.fast = 0;
              state.nextScenario = (u16)(session.sequence + 1);
              state.runAgain = 0U;
              return 1U;
            }
          }
        }
      }
      script_finish_scenario();
      return 2U;
    case OP_NEWLINE:
      /* Reset column, increment row, normalize and step capture unless next word is FF90. */
      if (state.pc[1] != OP_REPLAY_SKIP_BEGIN) {
        state.col = 0U;
        state.row = (u8)(state.row + 1);
        text_wrap_cursor(&state.col, &state.row, state.columns, state.rows);
        text_capture_next_row();
      }
      state.runAgain = 1U;
      state.pc++;
      goto finish_command;
    case OP_WAIT_ADVANCE:
      /* Wait for advance or forced tick. Finish without erasing the body. */
      state.runAgain = 0U;
      state.fast = 0;
      state.textActive = 1;
      if ((forced != 0) || (msg_poll_advance() != 0)) {
        msg_finish_advance(OP_WAIT_ADVANCE);
        state.pc += 1;
      }
      slots_set_text_speech_flag(0);
      goto finish_command;
    case OP_CLEAR_PAGE:
      /* Clear ordinary page if H+144 is zero. Always reset capture. */
      if (session.stackMode == 0) {
        msg_clear_page(0);
      }
      text_capture_reset();
      state.pc += 1;
      goto finish_command;
    case OP_WAIT_PAGE:
      /* Wait like FFFD, then clear page, reset first-glyph state and capture. */
      state.runAgain = 0U;
      state.fast = 0;
      state.textActive = 1;
      if ((forced != 0) || (msg_poll_advance() != 0)) {
        msg_finish_advance(OP_WAIT_PAGE);
        text_capture_reset();
        state.pc += 1;
      }
      slots_set_text_speech_flag(0);
      goto finish_command;
    case OP_CALLBACK_SOUND:
      /* Call 0893B848+8 with arg. Play sound 1..37 via 08829C78. */
      state.fast = 0;
      fade_api.call8(state.pc[1]);
      soundCmd = state.pc;
      operand = soundCmd[2];
      /* Separate lower and upper tests at 08805544 and 0880554C. */
      switch (is_positive(operand)) {
      case 0:
        break;
      default:
        if (operand < 0x26) {
          sound_play_rotating_effect(operand);
          soundCmd = state.pc;
        }
        break;
      }
      state.pc = soundCmd + 3;
      goto finish_command;
    case OP_TRANSITION_12:
      /* Poll callback 12 then clear speaker. */
    case OP_TRANSITION_11:
      /* Poll callback 11 then 088048FC. */
    case OP_TRANSITION_9:
      /* Poll callback 9 then clear speaker. */
    case OP_TRANSITION_8:
      /* Poll callback 8 via 088047A8 then 088048FC. */
      state.runAgain = 0U;
      state.fast = 0;
      operand = msg_scale_transition_step(state.pc[1], 2.0f);
      if (script_run_fade_command(state.pc[0], operand, forced) != 0) {
        state.runAgain = 1U;
        state.pc += 2;
      }
      goto finish_command;
    case OP_STOP_TRACKS:
      /* Wait for 08890188(1) to stop both channels, clear speaker. */
      state.runAgain = 0U;
      state.fast = 0;
      if (audio_transition_both_to_sentinel(1) != 0) {
        state.runAgain = 1U;
        state.pc += 2;
        msg_clear_speaker(0);
      }
      goto finish_command;
    case OP_DELAY:
      /* Wait for scaled S+08 to exceed ticks or forced mode. Unlocked confirm presets ticks+1.
       * Reset counter on completion. */
      operand = state.pc[1];
      if ((state.inputLock == 0) && (state.buttons & 0x2000)) {
        state.ticks = (u16)(operand + 1);
      }
      state.runAgain = 0U;
      state.fast = 0;
      oldTicks = state.ticks;
      state.ticks = (u16)(oldTicks + msg_scaled_step(1));
      if ((forced != 0) || ((s32)operand < (s32)state.ticks)) {
        state.ticks = 0U;
        state.runAgain = 0U;
        state.pc += 2;
      }
      goto finish_command;
    case OP_WAIT_VOICE:
      /* Wait on 08804B40, reset voice state and clear page. */
      state.runAgain = 0U;
      state.fast = 0;
      if (msg_voice_wait_ready(OP_WAIT_VOICE) != 0) {
        dialogue_reset_after_scenario();
        msg_clear_page(0);
        state.pc += 1;
      }
      goto finish_command;
    case OP_WAIT_VOICE_CONFIRM:
      /* Like FFF3 with confirm override. */
      state.runAgain = 0U;
      state.fast = 0;
      if (msg_voice_wait_ready(OP_WAIT_VOICE_CONFIRM) != 0) {
        dialogue_reset_after_scenario();
        msg_clear_page(0);
        state.pc += 1;
      }
      goto finish_command;
    case OP_LOCK_INPUT:
      /* Restore configured auto and set S+0F. */
      msg_restore_auto_mode();
      afterLock = state.pc + 1;
      lockTest = state.pc[0] ^ OP_LOCK_INPUT;
      goto update_lock;
    case OP_UNLOCK_INPUT:
      /* Clear S+0F. */
      afterLock = state.pc + 1;
      lockTest = opcode ^ OP_LOCK_INPUT;
    update_lock:
      state.inputLock = (u8)(lockTest == 0);
      state.fast = 0;
      state.runAgain = 1U;
      state.pc = afterLock;
      goto finish_command;
    case OP_MESSAGE:
      /* Start message, log ID, render inline speaker, save voice metadata. Omit bracketed field for
       * m=FFFF. */
      state.runAgain = 0U;
      state.fast = 0;
      if ((state.fadeRequired != 1) || (msg_fade_in_step(0x10) != 0)) {
        fade_api.call10(0);
        if (session.stackMode != 0) {
          if (session.stackCount == 3) {
            oldScroll = session.scroll;
            scroll = oldScroll + msg_scaled_step(6);
            session.scroll = scroll;
            if ((scroll & 0xFFFF) >= 0x54) {
              session.scroll = 0x54U;
              goto rotate_stack;
            }
          } else {
          rotate_stack:
            nextSlot = session.stackSlot + 1;
            session.stackSlot = nextSlot;
            if ((nextSlot & 0xFF) >= 3) {
              session.stackSlot = 0U;
            }
            count = session.stackCount + 1;
            session.stackCount = count;
            if ((count & 0xFF) >= 3) {
              session.stackCount = 3U;
            }
            page = state.stackPages[session.stackSlot];
            dialogue_clear_page(page, (session.stackSlot + 5) & 0xFF);
            session.scroll = 0U;
            goto start_message;
          }
        } else {
        start_message:
          if (state.kindValue == 0) {
            state.selectedKind = 0;
          }
          message = state.pc;
          session.message = (u16)message[1];
          if (state.resumed != 1) {
            msg_history_append(message[1], session.historyAux, 0);
            message = state.pc;
          }
          state.resumed = 0U;
          nameWords = dialogue_render_label_slot(message, 3, 0);
          /* The slot renderer returns words beyond the two-word prefix. */
          nameBytes = nameWords * 2 + 4;
          state.pc = (u16 *)((u8 *)message + nameBytes);
          if ((forced == 0) && (state.read == 0) && (state.read != state.previousRead) &&
              (state.voiceGate == 0) && (state.voice != 0xFFFF)) {
            msg_check_read_skip();
            msg_play_voice_relative(state.voice);
          }
          session.voice = state.voice;
          session.speaker = (u8)state.speaker;
        }
      }
      goto finish_command;
    case OP_SHORT_CAPTION:
      /* Render sliding label, cap 7. Single 0000 disables it. */
      script_handle_label7();
      goto finish_command;
    case OP_BOX_CAPTION:
      /* Build centered caption of up to 21 glyphs. */
      script_handle_boxed_label21();
      goto finish_command;
    case OP_WAIT_CAPTION:
      /* Step fade in, auto timer or advance, fade out, disable and advance. */
      script_wait_center_caption();
      goto finish_command;
    case OP_TRANSFER:
      /* Restore auto. In nonzero mode request scenario via S+C76 and return 1. Otherwise advance.
       */
      state.runAgain = 0U;
      state.fast = 0;
      msg_restore_auto_mode();
      if (game_runtime_flags.mode == 0) {
        state.pc += 2;
        goto finish_command;
      }
      event_hook_dispatch(3, session.scenario & 0xFFFF);
      state.nextScenario = (u16)state.pc[1];
      state.runAgain = 0U;
      state.pc += 2;
      return 1U;
    case OP_FADE_IN:
      /* Retry window fade in with step 16. */
      state.runAgain = 0U;
      state.fast = 0;
      if (msg_fade_in_step(0x10) != 0) {
        state.runAgain = 1U;
        state.pc += 1;
      }
      goto finish_command;
    case OP_FADE_OUT:
      /* Retry window fade out with step 16. */
      state.runAgain = 0U;
      state.fast = 0;
      if (msg_fade_out_step(0x10) != 0) {
        state.runAgain = 1U;
        state.pc += 1;
      }
      goto finish_command;
    case OP_START_MEDIA:
      /* Unless forced or blocked by 0880B300 call 0888AC40(id,flags,3,0). Flags 2008 hex except
       * first ID 1 uses zero. Set S+17 and S+C5C. Media type uncertain. */
      if (forced == 0) {
        if (scenario_use_alternate_menu_params() == 0) {
          mediaId = state.pc[1];
          if (mediaId == 1) {
            if (game_system_data.playedFirst != 0) {
              media_playback_init(mediaId, 0x2008, 3, 0);
            } else {
              media_playback_init(mediaId, 0, 3, 0);
            }
            game_system_data.playedFirst = 1U;
          } else {
            media_playback_init(mediaId, 0x2008, 3, 0);
          }
          state.mediaActive = 1U;
          state.mediaTimer = 8;
        }
      }
      state.runAgain = 0U;
      state.pc += 2;
      goto finish_command;
    case OP_IF_STAT:
      /* Jump if 08813310 finds a nonzero stat. */
      script_branch_stat_nonzero();
      goto finish_command;
    case OP_IF_NO_STAT:
      /* Jump if that test fails. */
      script_branch_stat_zero();
      goto finish_command;
    case OP_SKIP_E9:
      /* Advance and yield. */
      state.runAgain = 0U;
      state.fast = 0;
      state.pc += 2;
      goto finish_command;
    case OP_SKIP_E8:
      /* Advance and yield. */
      state.runAgain = 0U;
      state.fast = 0;
      state.pc += 1;
      goto finish_command;
    case OP_WAIT_COUNTER:
      /* Increment S+C80 until greater than ticks or confirm. No local reset. */
      script_wait_counter_or_confirm();
      goto finish_command;
    case OP_SESSION_MODE:
      /* Write H+FC only for 0..2. */
      state.runAgain = 1U;
      state.fast = 0;
      sessionMode = state.pc[1];
      operand = sessionMode;
      if ((s32)operand < 3) {
        session.modeFC = (s8)operand;
      }
      state.pc += 2;
      goto finish_command;
    case OP_SET_C74:
      /* Store S+C74. */
      state.runAgain = 1U;
      state.fast = 0;
      script_set_fade_draw_mode(state.pc[1] & 0xFF);
      state.pc += 2;
      goto finish_command;
    case OP_EFFECT_3:
      /* Clear speaker at zero, then increase S+C6C to 255. */
    case OP_EFFECT_1:
      /* Clear speaker at zero, then decrease S+C6C to -255. */
      if (state.effectLevel == 0) {
        msg_clear_speaker(1);
      }
      /* fallthrough */
    case OP_EFFECT_2:
      /* Decrease S+C6C to zero via 08809C10. */
    case OP_EFFECT_0:
      /* Increase S+C6C to zero via 08809BA0. */
      state.runAgain = 0U;
      state.fast = 0;
      effectIndex = (u16)(OP_EFFECT_0 - state.pc[0]);
      operand = (forced != 0) ? 0x100 : msg_scale_transition_step(state.pc[1], 2.0f);
      if ((forced != 0) || (effectIndex >= 4) ||
          (script_level_step_callbacks[effectIndex](operand) != 0)) {
        state.runAgain = 1U;
        state.pc += 2;
      }
      goto finish_command;
    case OP_END_MODE_TWO:
      /* In mode 2 wait for 08890188(1), finish and return 2. Otherwise continue. */
      state.fast = 0;
      if (game_runtime_flags.mode == 2) {
        if (audio_transition_both_to_sentinel(1) == 0) {
          goto finish_command;
        }
        script_finish_scenario();
        return 2U;
      }
      state.runAgain = 1U;
      state.pc += 1;
      goto finish_command;
    case OP_SLOT_ONE:
      /* Poll 08812A88(id,mode,param,value,forced), loading slot 1 and saving IDs. */
      state.runAgain = 0U;
      state.fast = 0;
      if (script_op_load_slot1(state.pc[3], state.pc[1], state.pc[2], (s16)state.pc[4], forced) != 0) {
        state.pc += 5;
      }
      goto finish_command;
    case OP_SLOT_ONE_END:
      /* Wait for state 2 timer if applicable, then reset via 088129C8. */
      state.runAgain = 0U;
      state.fast = 0;
      if (script_op_slot1_wait_reset(forced) != 0) {
        state.pc += 1;
      }
      goto finish_command;
    case OP_SEEK_EFFECT:
      /* Drive 08810F64 toward target until done. */
      state.runAgain = 0U;
      state.fast = 0;
      if (script_op_move_toward_target(state.pc[1] & 0xFF, forced) != 0) {
        state.pc += 2;
      }
      goto finish_command;
    case OP_WAIT_EFFECT:
      /* Wait for countdown, input callback or forced completion via 0881104C. */
      state.runAgain = 0U;
      state.fast = 0;
      if (script_op_wait_countdown_or_input(forced) != 0) {
        state.pc += 1;
      }
      goto finish_command;
    case OP_SET_ATTRLL_KINDS:
      /* Apply kind to slots 1..6, level 1 if nonzero else 0. */
      state.runAgain = 0U;
      state.fast = 0;
      dialogue_set_all_slot_kinds(state.pc[1] & 0xFF, 1);
      state.pc += 2;
      goto finish_command;
    case OP_CLEAR_ALL_KINDS:
      /* Clear kinds and levels for slots 1..6. */
      state.runAgain = 0U;
      state.fast = 0;
      dialogue_set_all_slot_kinds(0, 1);
      state.pc += 1;
      goto finish_command;
    case OP_SET_KIND:
      /* For slot <7 and kind <6 store H+C4+slot and apply. Request level 1 via 0881BE40 even
       * outside guard. */
      state.runAgain = 0U;
      state.fast = 0;
      set_slot_kind(state.pc[1] & 0xFF, state.pc[2] & 0xFF);
      slot_set_alpha(state.pc[1] & 0xFF, 0, 1.0f);
      state.pc += 3;
      goto finish_command;
    case OP_CLEAR_KIND:
      /* Clear kind for slot <7 and request level 0. */
      state.runAgain = 0U;
      state.fast = 0;
      set_slot_kind(state.pc[1] & 0xFF, 0);
      slot_set_alpha(state.pc[1] & 0xFF, 0, 0.0f);
      state.pc += 2;
      goto finish_command;
    case OP_START_RAMP:
      /* Poll 08810378 with table index mode+1. */
      state.runAgain = 0U;
      state.fast = 0;
      if (scenario_set_shake_preset_step(state.pc[1], forced) != 0) {
        state.pc += 2;
      }
      goto finish_command;
    case OP_END_RAMP:
      /* Wait down timer for modes 1 or 2 then reset. */
      state.runAgain = 0U;
      state.fast = 0;
      if (msg_wait_timer_tick(forced) != 0) {
        state.pc += 1;
      }
      goto finish_command;
    case OP_START_CALLBACK:
      /* Poll 08957700[index] via 088095A0 for index <3, otherwise complete. */
      state.runAgain = 0U;
      state.fast = 0;
      if (screen_effect_start(state.pc[1] & 0xFF, state.pc[2] & 0xFF, state.pc[3]) != 0) {
        state.pc += 4;
      }
      goto finish_command;
    case OP_END_CALLBACK:
      /* Poll corresponding 08957718 callback with forced mode. */
      state.runAgain = 0U;
      state.fast = 0;
      if (screen_effect_step(forced) != 0) {
        state.pc += 1;
      }
      goto finish_command;
    case OP_INIT_SLOT_MODE:
      /* 0881E51C maps modes 0..4 to slot,7,8,9,14. Set mode and call 0881E4E4. */
      state.runAgain = 1U;
      state.fast = 0;
      slot_set_anim_mode(state.pc[1] & 0xFF, state.pc[2] & 0xFF);
      argument = state.pc[1] & 0xFF;
      slot_set_target_anim_mode(argument, state.pc[2] & 0xFF);
      slot_apply_anim(state.pc[1] & 0xFF);
      state.pc += 3;
      goto finish_command;
    case OP_SLOT_MODE:
      /* Set record byte +55 via 0881E644 for slot <7 except 1. */
      state.runAgain = 1U;
      state.fast = 0;
      slot_set_target_anim_mode(state.pc[1] & 0xFF, state.pc[2] & 0xFF);
      state.pc += 3;
      goto finish_command;
    case OP_SLOT_FLAG:
      /* Set flag and reset record pair via 0881E67C, same slot guard. */
      state.runAgain = 1U;
      state.fast = 0;
      slot_set_speech_mode(state.pc[1] & 0xFF, state.pc[2] & 0xFF);
      state.pc += 3;
      goto finish_command;
    case OP_SET_SELECTOR:
      /* Write 0896AC30+393 via 0881B2B0. */
      state.runAgain = 1U;
      state.fast = 0;
      slot_set_speaker(state.pc[1] & 0xFF);
      state.pc += 2;
      goto finish_command;
    case OP_INIT_EFFECT_4:
      /* Reset effect counters, set S+1A0 to 4 and S+1C0/1C1 to a/b. */
      state.runAgain = 0U;
      state.fast = 0;
      script_op_effect_begin(state.pc[1] & 0xFF, state.pc[2] & 0xFF, 4);
      state.pc += 3;
      goto finish_command;
    case OP_END_EFFECT_4:
      /* Wait for force, forced tick or S+1C2, then reset effect. */
      state.runAgain = 0U;
      state.fast = 0;
      if (script_op_effect_wait_end(state.pc[1] & 0xFF, forced) != 0) {
        state.pc += 2;
      }
      goto finish_command;
    case OP_SEEK_VALUE:
      /* Use low step byte if nonzero. Poll 0880ED38 toward target. Save full step and target at
       * S+1BA/1B8. */
      state.runAgain = 0U;
      state.fast = 0;
      if (scenario_step_noise_level(state.pc[1] & 0xFF, (s16)state.pc[2]) != 0) {
        state.step = (u16)state.pc[1];
        target = state.pc[2];
        state.pc += 3;
        state.target = target;
      }
      goto finish_command;
    case OP_INIT_PRESET:
      /* Configure 0880F740 from 08930A70[index] and x,y. Store kind and index. */
      state.runAgain = 0U;
      state.fast = 0;
      particles_start_preset(state.pc[3] & 0xFF, state.pc[4] & 0xFF, state.pc[1] & 0xFF, state.pc[2] & 0xFF);
      state.pc += 5;
      goto finish_command;
    case OP_WAIT_PRESET:
      /* Wait for 0880F9C0 in ordinary mode 0. Mode 2 fades by 16 before reset. */
      state.runAgain = 0U;
      state.fast = 0;
      state.presetActive = 1;
      if (particles_fade_out_step(forced, state.pc[1] & 0xFF) != 0) {
        state.pc += 2;
      }
      goto finish_command;
    case OP_INIT_BLEND:
      /* 0880A1A4 stores id, initializes level 0 or 255 for modes 0 or 2, otherwise polls
       * 0880A3E0(1). */
      state.runAgain = 0U;
      state.fast = 0;
      if (scenario_start_grid_effect_step(state.pc[2] & 0xFF, state.pc[1] & 0xFF) != 0) {
        state.pc += 3;
      }
      goto finish_command;
    case OP_END_BLEND:
      /* Wait for 0880A3E0(0) or forced mode then zero state. */
      state.runAgain = 0U;
      state.fast = 0;
      if (scenario_stop_grid_effect_step(forced) != 0) {
        state.pc += 1;
      }
      goto finish_command;
    case OP_IF:
      /* Record result at S+20+block. On failure scan for same-ID alternative or end. */
      script_if();
      goto finish_command;
    case OP_ELSE_IF:
      /* Skip taken branch chain or test this alternative. See scanner details. */
      script_else_if();
      goto finish_command;
    case OP_ELSE:
      /* Scan to matching FFDB. */
      script_else();
      goto finish_command;
    case OP_END_IF:
      /* Consume end marker. */
      script_end_if();
      goto finish_command;
    case OP_ADD_STAT:
      /* Add to valid stat. First such command this tick can sound and yield on a nonzero change. */
      script_add_stat(forced, statCommands);
      statCommands++;
      goto finish_command;
    case OP_IF_MIN_STAT:
      /* Jump if valid signed stat is at least unsigned min. */
      script_branch_stat_at_least();
      goto finish_command;
    case OP_IF_COMPARE_STATS:
      /* Jump if both valid and stat[id] >= stat[other]. */
      script_branch_stat_ge_stat();
      goto finish_command;
    case OP_RANDOM_JUMP:
      /* Random(100) modulo byte count selects label. Keep list nonempty and below 256. */
      script_random_jump();
      goto finish_command;
    case OP_WEIGHTED_JUMP:
      /* Up to 16 pairs. Zero total uses sum. Jump at first cumulative u16 weight above draw,
       * otherwise fall through. */
      script_weighted_jump();
      goto finish_command;
    case OP_SKIP_88:
      /* Advance and continue. */
      script_skip_two_words();
      goto finish_command;
    case OP_WAIT_AUDIO:
      /* Wait while slot <3, threshold >= first 0882A788 output and 0882A2F4 active. Slot 2 also
       * needs gate. Units uncertain. */
      func_08813FC4();
      goto finish_command;
    case OP_SELECT_SLOT_ONE:
      /* Select ID by three local flags weighted 4,2,1. Poll 0881E1D8(1,id,param) unless forced,
       * save selection. */
      script_select_by_three_flags(forced);
      goto finish_command;
    case OP_SET_PAIR:
      /* Store S+C7C and S+C7E. Consume third operand too. */
      func_08814074();
      goto finish_command;
    case OP_TILE_SIZE:
      /* Start a size run at current cell. At origin clear and flush main surface. */
      state.runAgain = 0U;
      state.fast = 0;
      operand = 8;
      if ((state.row == 0) && (state.col == 0) && (session.runStarts[0] == 0)) {
        runIndex = 0;
      } else {
        runIndex = 1;
        if (session.runStarts[1] != 0) {
          runIndex = 2;
          if (session.runStarts[2] != 0) {
            runIndex = 3;
            if (session.runStarts[3] != 0) {
              runIndex = 4;
              if (session.runStarts[4] != 0) {
                runIndex = 5;
                if (session.runStarts[5] != 0) {
                  runIndex = 6;
                  if (session.runStarts[6] != 0) {
                    runIndex = session.runStarts[7] == 0 ? 7 : 0;
                  }
                }
              }
            }
          }
        }
      }
      operand = runIndex;
      if ((s32)operand < 8) {
        session.runStarts[operand] = (s8)((state.row * 0x16) + state.col);
        dialogue_set_tile_run_size(state.pc[1], state.pc[2], 1, operand & 0xFF, state.row);
        if ((state.row == 0) && (state.col == 0)) {
          dialogue_clear_page(state.page, 0);
          dialogue_flush_page(state.page, 0, 0);
        }
      }
      state.pc += 3;
      goto finish_command;
    case OP_SKIP_93:
      /* Advance and yield. */
      state.runAgain = 0U;
      state.fast = 0;
      state.pc += 3;
      goto finish_command;
    case OP_SET_CURRENT_THREE:
      /* Set H+12 to 3. */
      func_088140A8();
      goto finish_command;
    case OP_IF_SESSION_ID:
      /* Jump if valid low 12 bits equal byte H+AF. */
      script_branch_on_session_id();
      goto finish_command;
    case OP_IF_RANK:
      /* Rank qualifying stats via 0881342C and jump on ID match. */
      script_branch_stat_rank();
      goto finish_command;
    case OP_PUSH_LABEL:
      /* Push explicit label up to depth 16. */
      script_push_label_command();
      goto finish_command;
    case OP_POP_JUMP:
      /* Pop and jump unless result FFFF (includes empty). */
      script_pop_jump();
      goto finish_command;
    case OP_DISCARD_LABEL:
      /* Pop without branching. */
      script_discard_label();
      goto finish_command;
    case OP_REPLAY_SKIP_BEGIN:
      /* Set S+15. If 1 start new row. Enclosed text omitted in page replay. */
      script_begin_replay_skip();
      goto finish_command;
    case OP_REPLAY_SKIP_END:
      /* Clear S+15 and conditionally call 08807604. */
      script_end_replay_skip();
      goto finish_command;
    case OP_REGISTER:
      /* Update register 0..7. Top two bits 0 assign, 1 add, 2 subtract, 3 no arithmetic. Clamp
       * magnitude and result to 0..10000. */
      script_register_command();
      goto finish_command;
    case OP_START_RESOURCE:
      /* Remember ID and call 0882E9B4(id,0x2008,0,0). */
      script_op_media_start();
      goto finish_command;
    case OP_WAIT_RESOURCE:
      /* For remembered ID <5 wait for 0882F3E0(0)==1 and zero ID. */
      script_op_media_wait();
      goto finish_command;
    case OP_LOAD_OVERLAY:
      /* Require id <105, a=1..128 and b<=60. On success call 0888D098 and log. Only failure skips
       * extra word. */
      script_cmd_image_load();
      goto finish_command;
    case OP_SHOW_OVERLAY:
      /* Wait for 0888D038 then set S+1E4. */
      script_cmd_image_wait_load();
      goto finish_command;
    case OP_HIDE_OVERLAY:
      /* Set S+1E5 and wait for S+1E4 and S+1E6 to clear, then reset. */
      script_op_image_wait_ready();
      goto finish_command;
    case OP_SET_SELECTOR_B:
      /* Write 0896AC30+3B9. */
      script_op_set_secondary_selector();
      goto finish_command;
    case OP_IF_HIGHEST:
      /* First strictly greatest positive stat wins, default 255. Jump if expected wins. */
      script_branch_highest_stat();
      goto finish_command;
    case OP_INIT_LEVEL:
      /* Zero H+140, poll 088095A0(2,0,0), save callback result at H+142. */
      script_op_start_wave_texture();
      goto finish_command;
    case OP_LEVEL:
      /* Move H+140 toward target. Zero speed becomes 1, >=255 snaps. At target zero reset via
       * 08809644. */
      script_op_fade_wave_texture();
      goto finish_command;
    case OP_INIT_OVERLAY_B:
      /* Initialize S+1EC..1F4 for id=0, a=1..128 and b<=60. Else reset. */
      script_op_image2_load();
      goto finish_command;
    case OP_END_OVERLAY_B:
      /* Set S+1F3, wait for S+1F2 and S+1F4 zero then reset. */
      script_op_image2_wait_ready();
      goto finish_command;
    case OP_SELECT_KIND:
      /* Kinds 1..4 select 3,4,6,254. Store value if 2 or nonzero kind and value !=FFFF. Kind >=5
       * resets. */
      script_op_ff37_select_kind();
      goto finish_command;
    case OP_STACK_MODE:
      /* Set stacked message mode. 1 initializes three slots, 3 begins exit, others disable. */
      script_set_message_stack_mode();
      goto finish_command;
    case OP_STACK_STEP:
      /* Run stack entry or exit transition, advance once settled. */
      script_step_message_stack();
      goto finish_command;
    case OP_RESET_SLOTS:
      /* Reset seven IDs, flags and effects via 0880C5FC. */
      state.runAgain = 0U;
      state.fast = 0;
      dialogue_reset_slots();
      state.pc += 1;
      goto finish_command;
    case OP_LOAD_SLOT:
      /* Resolve and prepare nonzero slot via 0880C68C, retry until ready. */
      state.runAgain = 0U;
      state.fast = 0;
      if (script_op_slot_prepare(state.pc[1] & 0xFF, state.pc[2], forced) != 0) {
        state.pc += 3;
      }
      goto finish_command;
    case OP_STEP_SLOTS:
      /* Apply scaled duration to active slots via 0880C814, retry until done. */
      state.runAgain = 0U;
      state.fast = 0;
      if (script_op_slots_apply_duration(state.pc[1] & 0xFF, state.pc[2], forced) != 0) {
        state.pc += 3;
      }
      goto finish_command;
    case OP_SLOT_MASK:
      /* Build forward and reverse lists for bits 3..6. */
      state.runAgain = 0U;
      state.fast = 0;
      func_0880CA28(state.pc[1]);
      state.pc += 2;
      goto finish_command;
    case OP_EFFECT_MODE:
      /* Select S+1A0 and S+C7B preset via 0880CC28. Mode 5 waits on 08810F64. */
      state.runAgain = 0U;
      state.fast = 0;
      if (script_op_select_effect_preset(state.pc[1]) != 0) {
        state.pc += 2;
      }
      goto finish_command;
    case OP_SUPPRESS_CHOICE_HOOK:
      /* Set S+41C to bypass 088691DC once at menu setup. */
      func_08815154();
      goto finish_command;
    case OP_PREPARE_NINE:
      /* Poll 088151A8 for resource 7, clear S+43C area and invoke callback. */
      script_op_image2_upload();
      goto finish_command;
    case OP_FADE_NINE_IN:
      /* Stagger nine levels by four ticks each, add 0.02 to 1 then clear speaker. */
      script_op_stagger_in();
      goto finish_command;
    case OP_FADE_NINE_OUT:
      /* Reverse staggered effect, clear state and invoke callback. */
      script_op_stagger_out();
      goto finish_command;
    case OP_SKIP_2B:
      /* Advance and yield. */
      script_op_advance_yield_ff2b();
      goto finish_command;
    case OP_SKIP_2A:
      /* Advance and yield. */
      script_op_advance_yield_ff2a();
      goto finish_command;
    case OP_ACTION_SLOT:
      /* Unless 08815C68, set action on slot. Values >=9 clear. */
      func_088154F0();
      goto finish_command;
    case OP_ACTION_ID:
      /* Unless 08815C68, apply to last matching slot 3..6. */
      func_08815550();
      goto finish_command;
    case OP_WAIT_ACTIONS:
      /* Wait for action bytes at 0896AC30+1DA/25A/35A all >=9. */
      func_088155B0();
      goto finish_command;
    case OP_HIGHLIGHT:
      /* White selected slot, tint others among 1..6. */
      script_highlight_slot();
      goto finish_command;
    case OP_POSITION:
      /* Set or add slot position immediately. */
      func_088156C0();
      goto finish_command;
    case OP_RGB:
      /* Set slot RGB immediately. */
      script_set_rgb_command();
      goto finish_command;
    case OP_SLOT_PARAM:
      /* Store mode and signed value via 0880CE60. */
      script_cmd_slots_set_mode();
      goto finish_command;
    case OP_SLOT_PAIR_A:
      /* Store signed pair via 0880CF38. */
      script_cmd_slots_set_rgb();
      goto finish_command;
    case OP_SLOT_PAIR_B:
      /* Store second signed pair via 0880D018. */
      script_cmd_slots_set_offset();
      goto finish_command;
    case OP_MOVE:
      /* Animate absolute or relative position. */
      func_088158BC();
      goto finish_command;
    case OP_TIMED_RGB:
      /* Set RGB and duration, set flag 0100 hex if timed. */
      script_timed_rgb_command();
      goto finish_command;
    case OP_TIMED_PARAM:
      /* Target base+delta, start timer, set flag 40 hex. */
      script_cmd_slots_start_move();
      goto finish_command;
    case OP_MOTION:
      /* Set motion pairs and timers via 0880D3F0. Axis tests use x or dx and x or dy. */
      func_08815A04();
      goto finish_command;
    case OP_WAIT_SLOTS:
      /* Wait for slot flags to clear. */
      script_wait_slots_idle();
      goto finish_command;
    case OP_STALL_0F:
      /* Empty 088102EC. Yield at same PC. */
      unused_noop_g();
      goto finish_command;
    case OP_INDEX_JUMP:
      /* Jump via p[byte H+2D]. No sequential size established. */
      script_jump_by_session_index();
      goto finish_command;
    case OP_STALL_0D:
      /* Empty 0881034C. Yield at same PC. */
      unused_noop_h();
      goto finish_command;
    case OP_SKIP_0C:
      /* Advance and yield. */
      state.fast = 0;
      state.pc += 1;
      goto finish_command;
    case OP_SKIP_07:
      /* Advance and yield. */
    case OP_SKIP_08:
      /* Advance and yield. */
    case OP_SKIP_0A:
      /* Advance and yield. */
    case OP_SKIP_0B:
      /* Advance and yield. */
      state.fast = 0;
      state.pc += 2;
      goto finish_command;
    case OP_SKIP_09:
      /* Advance and yield. */
      state.fast = 0;
      state.pc += 3;
      goto finish_command;
    case OP_IF_ALL_LOCAL:
      /* Jump if all local flags set. */
    case OP_IF_ALL_GLOBAL:
      /* Jump if all global flags set. */
    case OP_IF_NOT_LOCAL:
      /* Jump if local flag clear. */
    case OP_IF_NOT_GLOBAL:
      /* Jump if global flag clear. */
    case OP_IF_LOCAL:
      /* Jump if local flag set. */
    case OP_IF_GLOBAL:
      /* Jump if global flag set. */
    case OP_JUMP:
      /* Jump unconditionally. */
      state.runAgain = 1U;
      state.fast = 0;
      state.pc = script_resolve_flag_branch(state.pc);
      goto finish_command;
    case OP_IF_CURRENT:
      /* Jump if valid ID equals H+12. */
      script_branch_current_id();
      goto finish_command;
    case OP_IF_OTHER:
      /* Jump if current-ID test fails. */
      script_branch_other_id();
      goto finish_command;
    case OP_IF_TEST:
      /* Jump when expression true, else skip entire record. */
      state.runAgain = 1U;
      state.fast = 0;
      destinationIndex = script_eval_branch_conditions(state.pc, &operand);
      if (destinationIndex == 0xFFFF) {
        state.pc += operand;
      } else {
        state.pc = script_lookup_text_with_hook(state.pc[destinationIndex]);
      }
      goto finish_command;
    case OP_CLEAR_LOCAL:
      /* Clear local flag. */
    case OP_CLEAR_GLOBAL:
      /* Clear global flag. */
    case OP_SET_LOCAL:
      /* Set local flag. */
    case OP_SET_GLOBAL:
      /* Set global flag. */
      script_apply_flag_command();
      state.runAgain = 1U;
      state.fast = 0;
      state.pc += 2;
      goto finish_command;
    case OP_SET_ATTR:
      /* Set S+0A. Effect on text uncertain. */
      value = state.pc[1];
      state.runAgain = 1U;
      state.attr = (s8)value;
      state.fast = 0;
      state.pc += 2;
      goto finish_command;
    case OP_TEXT_STYLE:
      /* Set S+0B glyph colour bank. */
      state.runAgain = 1U;
      state.fast = 0;
      state.style = (s8)state.pc[1];
      state.pc += 2;
      goto finish_command;
    case OP_WAIT_OR_DELAY:
      /* Wait for S+08 >= ticks. FFFF waits for advance or forced mode. Reset counter and delay. */
      state.runAgain = 0U;
      state.fast = 0;
      if (state.pc[1] == 0xFFFF) {
        if (forced != 0 || msg_poll_advance() != 0)
          state.ticks = 0xFFFF;
      } else {
        elapsed = state.ticks;
        state.ticks = elapsed + msg_scaled_step(1);
      }
      if ((s32)state.ticks >= (s32)state.pc[1]) {
        state.ticks = 0U;
        state.delay = 0;
        state.runAgain = 1U;
        state.pc += 2;
      }
      goto finish_command;
    case OP_TRACK_A:
      /* Resolve FFE0/FFF0 to H+A0/A2. Poll 0881305C, store resolved ID at H+A0, also A2 if <10. */
      state.runAgain = 0U;
      state.fast = 0;
      operand = script_resolve_track_a(state.pc[1]);
      if ((forced != 0) || (script_transition_track_a_step(operand) != 0)) {
        store_track_cache(session.trackA, operand, 0xA);
        script_set_state_and_advance(0, 2);
      }
      goto finish_command;
    case OP_AUDIO_CUE:
      /* Mode 0 resets cue flags and can call 08829A60 for id <22 when allowed. */
      state.runAgain = 0U;
      state.fast = 0;
      if ((forced != 0) || (script_op_play_cue(state.pc[1], state.pc[2] & 0xFF) != 0)) {
        script_set_state_and_advance(0, 3);
      }
      goto finish_command;
    case OP_VOICE:
      /* Skip id >=0AC3 hex. Update selector, cap stored speaker at 13, poll voice callback and set
       * S+184. */
      state.runAgain = 0U;
      state.fast = 0;
      if ((s32)state.pc[1] >= 0xAC3) {
        script_set_state_and_advance(0, 3);
      } else {
        state.speaker = (u8)state.pc[2];
        if (slot_find_character(state.speaker) == 0) {
          slot_set_speaker(0xFF);
        } else {
          if (slot_get_speaker() < 7) {
            slot_set_speaker_for_character(state.speaker);
          }
        }
        if ((s32)state.speaker >= 0xD) {
          state.speaker = 0xDU;
        }
        operand = OP_VOICE - state.pc[0];
        if ((forced != 0) || ((s32)operand >= 2) ||
            (voiceArg = state.pc[1], callback = script_voice_callbacks[operand], (callback(voiceArg) != 0))) {
          newVoice = state.pc[1];
          state.voice = newVoice;
          script_set_state_and_advance(0, 3);
        }
      }
      goto finish_command;
    case OP_TRACK_B:
      /* Resolve FFE1/FFF1 to H+A4/A6. 08813250 maps nonzero to FFFF for playback. Cache resolved ID
       * at A4 and zero also at A6. */
      state.runAgain = 0U;
      state.fast = 0;
      /* The callee ignores a1, but the caller explicitly supplies the low byte. */
      value = state.pc[2];
      operand = script_resolve_track_b(state.pc[1], value & 0xFF);
      if ((forced != 0) || (script_transition_track_b_step(operand, 1) != 0)) {
        store_track_cache(session.trackB, operand, 1);
        script_set_state_and_advance(0, 3);
      }
      goto finish_command;
    case OP_SOUND:
      /* Play effect if id <38. */
      state.runAgain = 0U;
      state.fast = 0;
      if ((forced != 0) || (script_play_sound_effect(state.pc[1]) != 0)) {
        script_set_state_and_advance(0, 2);
      }
      goto finish_command;
    case OP_SHUFFLED_CHOICE:
      /* Shuffle five indices before building choice rows. */
    case OP_CHOICE:
      /* Open ordered choice list. Selection replaces PC. */
      state.runAgain = 0U;
      state.fast = 0;
      if ((state.fadeRequired != 1) || (msg_fade_in_step(0xFF) != 0)) {
        fade_api.call10(0);
        text_capture_reset();
        choice_build_text_rows(state.pc[1], state.pc[2], state.pc[0], 1);
        if (game_runtime_flags.mode == 0) {
          scenario_save_for_snapshot_menu(game_runtime_flags.mode);
          if (state.suppressHook == 0) {
            snapshot_store_slot(1, 0, 1);
          }
        }
        state.suppressHook = 0U;
        if (forced != 0) {
          msg_reset_advance(1, 1);
          return 3U;
        }
        goto finish_command;
      }
      goto finish_command;
    default:
      /* text_render_tick also consumes OP_MARK_BEGIN (two words, save style)
       * and OP_MARK_END (one word). Neither draws a cell. */
      glyph = 0xD80;
      state.textActive = 1;
      if (state.glyph == 0xD80) {
        glyph = state.pc[0];
        if (state.glyph == glyph) {
          state.delay = 0;
        }
      }
      soundFlag = state.started;
      if (soundFlag == 0) {
        state.glyph = 0U;
        state.started = 1U;
        text_set_reveal_counter(0xC);
        soundFlag = state.soundEnabled;
        state.glyphCounter = 0;
        if (soundFlag == 1) {
          soundFlag = state.pc[0] != 0x29;
          state.soundAllowed = soundFlag;
        }
      }
      text_render_tick();
    }
  finish_command:
    /* Only a value of one requests another fetch in the same tick. */
    if (state.runAgain != 1) {
      return 0U;
    }
    goto fetch;
  }
}

#undef state
#undef session