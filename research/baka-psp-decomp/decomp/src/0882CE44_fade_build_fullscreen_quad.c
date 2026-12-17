typedef struct {
    u16 u, v;
    u32 color;
    s16 x, y, z, pad;
} Vertex;

void fade_build_fullscreen_quad(Vertex *p, s32 a) {
    u32 base = 0x00FFFFFF;
    s32 v;
    s32 i;
    u32 color;

    if (a < 0) base = 0;
    v = a;
    if (a < 0) v = -a;
    color = ((v & 0xFF) << 24) | base;

    p[0].color = color;
    p[0].x = p[1].x = 0;
    p[2].x = p[3].x = 480;
    p[0].y = p[2].y = 0;
    p[1].y = p[3].y = 272;
    p[0].u = p[1].u = 0;
    p[2].u = p[3].u = 480;
    p[0].v = p[2].v = 0;
    p[1].v = p[3].v = 272;
    for (i = 1; i < 6; i++) {
        p[i].color = color;
    }
}
