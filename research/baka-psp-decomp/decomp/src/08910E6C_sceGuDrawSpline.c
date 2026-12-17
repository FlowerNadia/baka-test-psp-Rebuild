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

void sceGuDrawSpline(u32 vtype, s32 ucount, s32 vcount, s32 uedge, s32 vedge, u32 indices, u32 vertices) {
    GuCtx *ctx = D_08AE9C88;
    u32 vt, ix;

    if (vtype) {
        vt = vtype & 0xffffffU;
        sendCommandi(ctx, 0x12, vt);
    }
    if (__builtin_expect(indices != 0, 1)) {
        sendCommandi(ctx, 0x10, ((indices >> 24) & 15) << 16);
        ix = indices & 0xffffffU;
        sendCommandi(ctx, 0x02, ix);
    }
    if (__builtin_expect(vertices != 0, 1)) {
        sendCommandi(ctx, 0x10, ((vertices >> 24) & 15) << 16);
        vertices = (vertices & 0xffffffU);
        sendCommandi(ctx, 0x01, vertices);
    }
    if (vtype & 0x1800) {
        sendCommandi(ctx, 0x04, 0x030001);
        sendCommandi(ctx, 0x10, ((indices >> 24) & 15) << 16);
        indices = (indices & 0xffffffU);
        sendCommandi(ctx, 0x02, indices);
    }
    sendCommandi(ctx, 0x06, (vedge << 18) | (uedge << 16) | (vcount << 8) | ucount);
    gu_update_list_stall();
}
