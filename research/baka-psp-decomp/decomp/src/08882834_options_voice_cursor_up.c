void options_move_voice_cursor(s32, s32);
s32 options_voice_cursor_up(void) { options_move_voice_cursor(0, -1); return 0; }