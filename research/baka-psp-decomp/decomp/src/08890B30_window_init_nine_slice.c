typedef struct {
    s32 a, b, c;
    u16 w, h;
    s16 u, v, x, y, cx, cy;
    u8 pad[12];
    s32 p;
    s16 q;
    u8 type, index;
    s32 r, extra;
} Item;

typedef struct {
    u16 w, h;
} Border;

extern Item *window_init_point_buffers(Item *, s32, s32);
extern void window_scale_grid_about_pivot(Item *, s32);
extern void panel_build_nine_slice_grid(Item *, s16, s16, s32, s32);
extern Border window_border_sizes[];

Item *window_init_nine_slice(Item *a, s16 x, s16 y, s32 w, s32 h, s32 p, s32 b, u8 type, u8 index, s32 extra) {
    a = window_init_point_buffers(a, w, h);
    a->b = b;
    a->c = 0;
    a->x = x;
    a->y = y;
    a->cx = x + w / 2;
    a->cy = y + h / 2;
    a->p = p;
    a->type = type;
    a->index = index;
    a->extra = extra;
    a->w = window_border_sizes[index].w;
    a->h = window_border_sizes[index].h;
    panel_build_nine_slice_grid(a, x, y, w, h);
    window_scale_grid_about_pivot(a, 0);
    return a;
}
