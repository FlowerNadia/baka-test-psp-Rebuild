typedef struct {
    s32 pad[2];
    u32 *cur;
    char gap[0xcc];
    s32 near_z;
    s32 far_z;
    s32 offset;
} Ctx;

static inline void sendCommandi(Ctx *ctx, s32 cmd, s32 arg) {
    *(ctx->cur++) = (cmd << 24) | arg;
}

static inline void sendCommandf(Ctx *ctx, s32 cmd, f32 arg) {
    union { f32 f; u32 i; } t;
    t.f = arg;
    sendCommandi(ctx, cmd, t.i >> 8);
}

void gu_set_context_depth_offset(Ctx *ctx, s32 offset) {
    s32 near_z = ctx->near_z, far_z = ctx->far_z;
    s32 lo, hi;
    f32 mid, scale;

    ctx->offset = offset;
    if (near_z < far_z) {
        lo = near_z;
        hi = far_z;
    } else {
        lo = far_z;
        hi = near_z;
    }
    mid = (f32)(near_z + far_z) * 0.5f;
    scale = mid - (f32)near_z;
    mid += (f32)offset;
    sendCommandf(ctx, 0x44, scale);
    sendCommandf(ctx, 0x47, mid);
    sendCommandi(ctx, 0xD6, lo);
    sendCommandi(ctx, 0xD7, hi);
}
