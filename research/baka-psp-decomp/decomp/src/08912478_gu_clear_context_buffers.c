typedef struct {
    u32 color;
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} V124;

typedef struct {
    u8 pad0[0x8];
    u32 *cmd;
    u8 padC[0x90];
    s32 mode;
    u8 padA0[0xC];
    s32 x;
    s32 y;
    s32 x2;
    s32 y2;
    u8 padBC[0x10];
    u32 color;
    u32 alpha;
    u32 z;
} C124;

static inline void emit(C124 *c, u32 x) {
    *c->cmd++ = x;
}

static inline void *getMem(C124 *c, s32 size) {
    u32 *orig = c->cmd;
    u32 *np = (u32 *)((u8 *)orig + size + 8);
    emit(c, 0x10000000 | ((((u32)np >> 24) & 0xF) << 16));
    emit(c, 0x08000000 | ((u32)np & 0xFFFFFF));
    c->cmd = np;
    return orig + 2;
}

static inline void drawArray(C124 *c, u32 prim, u32 vtype, s32 count, void *v) {
    emit(c, 0x12000000 | vtype);
    if (__builtin_expect(v != 0, 1)) {
        emit(c, 0x10000000 | ((((u32)v >> 24) & 0xF) << 16));
        emit(c, 0x01000000 | ((u32)v & 0xFFFFFF));
    }
    emit(c, 0x04000000 | ((prim << 16) | count));
}

void gu_clear_context_buffers(C124 *c, u32 flags) {
    u32 a = flags & 1;
    u32 b = (flags >> 1) & 1;
    u32 d = (flags >> 2) & 1;

    if (flags & 0x10) {
        s32 mode = c->mode;
        u32 alpha = c->alpha;
        u32 z = c->z;
        u32 color = c->color;
        V124 *v;
        s32 count;
        s32 i;
        if (mode == 3) {
            color |= alpha << 24;
        } else if (mode == 1) {
            color |= alpha << 31;
        } else if (mode == 2) {
            color |= alpha << 28;
        }
        if (__builtin_expect(mode == 3, 0)) {
            count = 32;
            v = getMem(c, 32 * sizeof(V124));
            for (i = 0; i < 32; i++) {
                s32 j = i / 2;
                s32 k = i % 2;
                v[i].x = (j + k) * 32;
                v[i].y = k * 272;
                v[i].color = color;
                v[i].z = z;
            }
        } else {
            count = 16;
            v = getMem(c, 16 * sizeof(V124));
            for (i = 0; i < 16; i++) {
                s32 j = i / 2;
                s32 k = i % 2;
                v[i].x = (j + k) * 64;
                v[i].y = k * 272;
                v[i].color = color;
                v[i].z = z;
            }
        }
        emit(c, ((d << 10) | (b << 9) | (a << 8)) | 0xD3000001);
        drawArray(c, 6, 0x80011C, count, v);
        emit(c, 0xD3000000);
    } else {
        s32 x = c->x;
        s32 y = c->y;
        s32 w = c->x2 - x + 1;
        s32 h = c->y2 - y + 1;
        s32 mode = c->mode;
        u32 alpha = c->alpha;
        u32 color = c->color;
        u32 z = c->z;
        V124 *v;
        if (mode == 3) {
            color |= alpha << 24;
        } else if (mode == 1) {
            color |= alpha << 31;
        } else if (mode == 2) {
            color |= alpha << 28;
        }
        v = getMem(c, 2 * sizeof(V124));
        v[0].color = color;
        v[0].x = x;
        v[0].y = y;
        v[0].z = z;
        v[1].color = color;
        v[1].x = x + w;
        v[1].y = y + h;
        v[1].z = z;
        emit(c, ((d << 10) | (b << 9) | (a << 8)) | 0xD3000001);
        drawArray(c, 6, 0x80011C, 2, v);
        emit(c, 0xD3000000);
    }
}