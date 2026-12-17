typedef struct {
    u32 pad[2];
    u32 *commands;
} Gu;

static inline void sendCommandi(Gu *g, s32 cmd, s32 arg) {
    *(g->commands++) = ((u32)cmd << 24) | (arg & 0xFFFFFF);
}

void gu_set_light_color(Gu *g, s32 light, s32 comp, u32 color) {
    switch (comp) {
    case 1:
        sendCommandi(g, light * 3 + 0x8F, color);
        break;
    case 2:
        sendCommandi(g, light * 3 + 0x90, color);
        break;
    case 4:
        sendCommandi(g, light * 3 + 0x91, color);
        break;
    case 3:
        sendCommandi(g, light * 3 + 0x8F, color);
        sendCommandi(g, light * 3 + 0x90, color);
        break;
    case 6:
        sendCommandi(g, light * 3 + 0x90, color);
        sendCommandi(g, light * 3 + 0x91, color);
        break;
    }
}