typedef struct {
    u8 pad[8];
    u32 *cur, *end;
    u8 pad10[8];
    u32 flags;
    u8 pad1c[0x30];
    u32 otherFlags;
    u8 pad50[0x6c];
    u32 status[2];
    void *base[2];
    s32 index;
} CmdState6;
extern CmdState6 gmo_command_context;
extern s8 D_08956F50[];

static inline s32 check_buf(CmdState6 *s, s32 words) {
    if (s->end < s->cur + words) {
        s->end = 0;
        return 0;
    }
    return 1;
}

static inline s32 has_other(CmdState6 *s) {
    if (s->otherFlags & 0x1000000) return 1;
    return 0;
}

void gmo_emit_texture_map_mode(void) {
    if (!(gmo_command_context.flags & 0x1000000)) return;
    if (!check_buf(&gmo_command_context, 2)) return;
    if (gmo_command_context.index >= 0) {
        *gmo_command_context.cur++ = (D_08956F50[gmo_command_context.status[gmo_command_context.index] & 15] << 8) | 0xc0000001;
    } else if (has_other(&gmo_command_context)) {
        *gmo_command_context.cur++ = 0xc0000002;
        *gmo_command_context.cur++ = 0xc1000302;
    } else {
        *gmo_command_context.cur++ = 0xc0000000;
    }
}
