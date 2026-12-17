typedef struct {u32 xy;u16 w,h;} Rect39;
typedef union {u64 raw;Rect39 r;} Rect39U;
typedef struct {void*tex;Rect39U*rect;u32*data;u32 count;} Atlas39;
extern Atlas39 sprite_resource_table[];
extern s32 sprite_active_resource;
extern u32 sprite_draw_state;
extern Rect39U sprite_stretch_descriptor;

void sprite_prepare_centered_scale(s32 a, s16 *x, s16 *y, u16 *w, u16 *h, f32 scale) {
    u32 index = a & 65535;
    Atlas39 *p = &sprite_resource_table[sprite_active_resource];
    if (index < p->count) {
        u16 oldw, oldh, dx, dy;
        u32 *data;
        sprite_stretch_descriptor.raw = p->rect[index].raw;
        oldw = sprite_stretch_descriptor.r.w;
        oldh = sprite_stretch_descriptor.r.h;
        data = p->data + index;
        sprite_stretch_descriptor.r.w = (s32)((f32)oldw * scale);
        sprite_stretch_descriptor.r.h = (s32)((f32)oldh * scale);
        sprite_draw_state = *data;
        dx = (oldw - sprite_stretch_descriptor.r.w) >> 1;
        dy = (oldh - sprite_stretch_descriptor.r.h) >> 1;
        *x += dx;
        *y += dy;
        *w = sprite_stretch_descriptor.r.w;
        *h = sprite_stretch_descriptor.r.h;
    }
}