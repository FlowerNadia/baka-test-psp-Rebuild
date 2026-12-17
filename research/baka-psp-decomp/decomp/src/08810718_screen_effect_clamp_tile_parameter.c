u16 screen_effect_clamp_tile_parameter(u16 a, u16 b, u16 c) {
    u16 r = c + ((c - b) * (255 - a)) / 128;
    if (c >= b) {
        if (r >= c) {
            r = c;
        }
    } else {
        if (r <= c) {
            r = c;
        }
    }
    return r;
}
