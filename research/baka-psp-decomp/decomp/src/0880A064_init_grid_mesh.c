typedef struct {
    u32 zero;
    u32 color;
    u16 x;
    u16 y;
    s16 kind;
    s16 pad;
} Vertex;

extern s32 D_08963400;
extern u16 D_08963404[21][62];
extern Vertex D_08963E30[682];

static inline void set_vertex(Vertex *v, u16 x, u16 y, s32 z, u32 color) {
    v->zero = 0;
    v->color = color;
    v->x = x;
    v->y = y;
    v->kind = z;
}

void init_grid_mesh(void) {
    s32 row, col, idx;
    D_08963400 = 0;
    for (row = 0; row < 21; row++) {
        for (col = 0; col < 31; col++) {
            set_vertex(&D_08963E30[row * 31 + col], (u16)(col * 16), (u16)(row * 16), 3, 0x00FFFFFF);
        }
        for (idx = 0; idx < 62; idx++) {
            D_08963404[row][idx] = (idx / 2) + (row + (idx % 2)) * 31;
        }
    }
    for (col = 0; col < 31; col++) {
        set_vertex(&D_08963E30[row * 31 + col], (u16)(col * 16), (u16)(row * 16), 3, 0x00FFFFFF);
    }
}
