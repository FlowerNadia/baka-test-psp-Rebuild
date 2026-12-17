extern s16 board_cpu_matchup_modifiers[][12];

s16 board_cpu_matchup_modifier(u8 a, u8 b) {
    if (a >= 9) {
        return 0;
    }
    if (b >= 9) {
        return 0;
    }
    return board_cpu_matchup_modifiers[b][a];
}