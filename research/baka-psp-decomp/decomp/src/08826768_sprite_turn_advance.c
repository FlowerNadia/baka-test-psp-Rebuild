extern u16 sprite_turn_phases[2];
extern void sprite_turn_update_angle(s32);

s32 sprite_turn_advance(s32 a, s32 b, s32 c) {
    s32 n = a & 255;
    s32 limit = b & 65535;
    s32 step = c & 65535;
    if (n >= 2)
        return 1;
    sprite_turn_phases[n] += step;
    if (sprite_turn_phases[n] >= limit) {
        sprite_turn_phases[n] = limit;
        sprite_turn_update_angle(n);
        return 1;
    }
    sprite_turn_update_angle(n);
    return 0;
}