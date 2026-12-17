static inline s32 is_valid(s32 *p) {
    return p != 0 && p[0] == (s32)((u8 *)p - 1);
}
s32 fpl_arena_is_empty(s32 *p) {
    if (!is_valid(p)) return 0;
    return p[3] == 0;
}