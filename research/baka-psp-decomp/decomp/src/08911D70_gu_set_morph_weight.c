typedef struct {
    s32 a, b;
    u32 *cur;
} Cmd;

extern Cmd *D_08AE9C88;

static inline void emit_cmd(u32 w) {
    u32 *p = D_08AE9C88->cur;
    *p++ = w;
    D_08AE9C88->cur = p;
}

void gu_set_morph_weight(s32 a, f32 f) {
    union {
        f32 f;
        u32 u;
    } v;
    u32 word;

    v.f = f;
    word = ((a + 0x2C) << 24) | (v.u >> 8);
    emit_cmd(0xFF000000);
    emit_cmd(word);
}