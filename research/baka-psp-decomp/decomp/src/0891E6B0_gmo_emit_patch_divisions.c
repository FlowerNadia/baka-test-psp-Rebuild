typedef struct { f32 x, y, z, w; } Vec;
typedef struct { u8 pad[24]; u32 flags; u8 pad2[148]; Vec *a, *b; } State;
typedef struct { u32 *cur; u32 end; } Buffer;
extern State gmo_command_context;
extern Buffer gmo_command_cursor;
extern Vec D_08956F40;
extern Vec *gmo_vec2_multiply(Vec *, Vec *, Vec *);

static __inline__ __attribute__((always_inline)) Vec *resolve(Vec *out, Vec *a, Vec *b) {
    if (!b) b = &D_08956F40;
    if (b) {
        if (a) b = gmo_vec2_multiply(out, a, b);
        a = b;
    }
    return a;
}

void gmo_emit_patch_divisions(void) {
    Vec temp;
    Vec *p;
    s32 x, y;
    State *s = &gmo_command_context;
    if (s->flags & 0x80000) {
        Buffer *b;
        p = resolve(&temp, s->a, s->b);
        x = (s32)p->x;
        y = (s32)p->y;
        if (x < 1) x = 1;
        if (y < 1) y = 1;
        if (x >= 65) x = 64;
        if (y >= 65) y = 64;
        b = (Buffer *)((char *)&gmo_command_cursor - 8);
        if (b[1].end < (u32)(b[1].cur + 1)) {
            b[1].end = 0;
            return;
        }
        *gmo_command_cursor.cur++ = (y << 8) | x | 0x36000000;
    }
}