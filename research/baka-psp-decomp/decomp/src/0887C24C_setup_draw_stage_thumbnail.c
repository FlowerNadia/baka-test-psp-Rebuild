typedef struct {
    char pad[0x650];
    char *p650;
    char pad2[0x5c];
    char *p6b0;
} Assets;

extern Assets sprite_resource_table;
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void *, s32, s32);
extern void sprite_draw_centered_scaled_uv(u16, s32, u16, u16, u32, f32);
extern void sprite_draw_centered_scale(u16, u16, u16, u16, u32, f32);
extern void sprite_draw_scaled_uv_about_point(u16, s32, s16, s16, s16, s16, u32, f32);

void setup_draw_stage_thumbnail(s16 x, s16 y, s32 index, s32 sel, u32 color, f32 scale) {
    s32 id = index & 255;
    s32 flag = sel & 255;
    s32 frame;
    s32 tx;
    s32 uv;
    u16 id0;
    s16 bottom;
    s16 right;
    s16 top;
    s16 left;
    s16 ax;
    s16 ay;
    if (scale <= 0.0f) {
        return;
    }
    if ((!(color & 0xff000000)) || (id >= 8)) {
        return;
    }
    sprite_set_active_resource(0x6b);
    texture_bind_with_offsets(sprite_resource_table.p6b0 + 12, 1, 1);
    id0 = 0x9b;
    uv = ((id % 4) * 112) + ((id / 4) * 0x4a0000);
    sprite_draw_centered_scaled_uv(id0, uv, (u16)x, (u16)y, color, scale);
    sprite_set_active_resource(0x65);
    texture_bind_with_offsets(sprite_resource_table.p650 + 12, 1, 1);
    frame = 0x5a;
    if (flag) {
        frame = 0x59;
    }
    ax = x - 2;
    ay = y - 2;
    sprite_draw_centered_scale((u16)frame, (u16)ax, (u16)ay, 0xffff, color, scale);
    tx = x + 4;
    left = (s16)tx;
    bottom = y + 2;
    right = x + 56;
    top = y + 37;
    id0 = 0x66;
    uv = 0xc20000;
    sprite_draw_scaled_uv_about_point(id0, uv, left, bottom, right, top, color, scale);
    uv = ((id + 1) << 3) + 0xce0000;
    sprite_draw_scaled_uv_about_point(0x68, uv, (tx = x + 44, (s16)tx), bottom, right, top, color, scale);
}