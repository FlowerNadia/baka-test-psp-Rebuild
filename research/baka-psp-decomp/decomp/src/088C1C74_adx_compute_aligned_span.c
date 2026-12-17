s32 adx_compute_aligned_span(s32 a, s32 b, s32 c, u32 d) {
    if (a == 0) {
        return (((u32)(c + b + d + 33)) / d) * d - c;
    } else {
        return (((u32)(c + b + d + 57)) / d) * d - c;
    }
}