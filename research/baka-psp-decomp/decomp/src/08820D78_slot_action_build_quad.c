typedef struct {
    u32 uv;
    u32 color;
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vertex;

extern u32 D_08935168[9][2][4];
extern Vertex D_08958820[2][4];

void slot_action_build_quad(u8 a, u8 b, s16 x, s16 y, u32 color) {
    s32 i;
    if (a < 9) {
        for (i = 0; i < 4; i++) {
            u32 uv = D_08935168[a][b][i];
            u32 d;
            D_08958820[b][i].uv = uv;
            D_08958820[b][i].color = color;
            d = uv - D_08935168[a][b][0];
            D_08958820[b][i].x = x + (d & 0xFFFF);
            D_08958820[b][i].y = y + ((d & 0xFFFF0000U) >> 16);
        }
    }
}
