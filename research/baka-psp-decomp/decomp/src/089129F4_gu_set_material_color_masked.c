typedef struct { u8 pad[8]; u32 *cur; } GuCtx;
static inline void sendCommand(GuCtx *ctx, u32 command, u32 value) {
    *ctx->cur++ = (command << 24) | (value & 0xffffff);
}

void gu_set_material_color_masked(GuCtx *ctx, u32 flags, u32 color) {
    if (flags & 1) {
        sendCommand(ctx, 0x55, color);
        sendCommand(ctx, 0x58, color >> 24);
    }
    if (flags & 2) sendCommand(ctx, 0x56, color);
    if (flags & 4) sendCommand(ctx, 0x57, color);
}
