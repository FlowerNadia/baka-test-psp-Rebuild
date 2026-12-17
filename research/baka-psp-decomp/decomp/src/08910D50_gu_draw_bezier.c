typedef struct {
    u32 pad[2];
    u32 *commands;
} GuCtx;

extern GuCtx *D_08AE9C88;
s32 gu_update_list_stall(void);

static inline void sendCommandi(GuCtx *ctx, u32 cmd, u32 arg) {
    u32 *p = ctx->commands;
    *p++ = (cmd << 24) | arg;
    ctx->commands = p;
}

void gu_draw_bezier(u32 vtype, s32 ucount, s32 vcount, u32 indices, u32 vertices) {
    GuCtx *ctx = D_08AE9C88;
    u32 vt, ix;

    if (vtype) {
        vt = vtype & 0xffffffU;
        sendCommandi(ctx, 0x12, vt);
    }
    if (__builtin_expect(indices != 0, 1)) {
        sendCommandi(ctx, 0x10, __builtin_allegrex_ext(indices, 24, 4) << 16);
        ix = indices & 0xffffffU;
        sendCommandi(ctx, 0x02, ix);
    }
    if (__builtin_expect(vertices != 0, 1)) {
        sendCommandi(ctx, 0x10, __builtin_allegrex_ext(vertices, 24, 4) << 16);
        vertices &= 0xffffffU;
        sendCommandi(ctx, 0x01, vertices);
    }
    if (vtype & 0x1800) {
        sendCommandi(ctx, 0x04, 0x030001);
        sendCommandi(ctx, 0x10, __builtin_allegrex_ext(indices, 24, 4) << 16);
        indices &= 0xffffffU;
        sendCommandi(ctx, 0x02, indices);
    }
    sendCommandi(ctx, 0x05, (vcount << 8) | ucount);
    gu_update_list_stall();
}
