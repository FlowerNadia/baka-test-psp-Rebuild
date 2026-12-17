typedef struct {
    s16 x, y;
    u16 a, b, c;
    u8 d, e, active, f, g, h;
    s32 color, other;
} Item;
typedef struct {
    s32 a;
    u8 pad[0x118];
    s32 b;
    u8 tail[0x34];
} Rec;
extern Rec extras_menu_state[];
extern struct {
    u8 pad[0x170];
    u8 *a;
    u8 pad2[0x4c];
    u8 *b;
} sprite_resource_table;
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void *, s32, s32);
extern void sprite_draw_id_at(u16, s16, s16, s32, s32);
extern void sprite_draw_id_uv_offset_at(s32, s32, s16, s16, s32, s32);
extern void sprite_draw_x_advance_at(u16, s32, s32, s16, s32, s32);
extern void extras_draw_track_title_row(u8, s16, s16, s32);
extern void extras_draw_track_number(s16, u8, u8, s16, s16, s32);

void extras_draw_track_item(Item *p) {
    Rec *r = &extras_menu_state[1];
    s16 x, y;
    if (p && p->active) {
        sprite_set_active_resource(0x1C);
        texture_bind_with_offsets(sprite_resource_table.b + 12, 0, 0);
        y = p->y;
        x = 0x4E;
        sprite_draw_x_advance_at(p->a, 0x192, x, y, 0xffff, p->color);
        if (p->d) {
            x = p->x + 4;
            y = p->y + 4;
            sprite_draw_id_at(r->a + 30, x, y, 0xffff, p->color);
        }
        if (p->e) {
            sprite_draw_id_uv_offset_at(0x6f, r->b * 16, (s16)(p->x + 4), (s16)(p->y + 4), 0xffff, p->color);
        }
        {
            u16 raw = p->c;
            x = p->x;
            y = p->y;
            extras_draw_track_number(raw, p->h, p->f, x, y, p->color);
        }
        x = p->x + 20;
        y = p->y + 4;
        sprite_draw_id_at(p->b, x, y, 0xffff, p->color);
        sprite_set_active_resource(0x17);
        texture_bind_with_offsets(sprite_resource_table.a + 12, 0, 0);
        x = p->x + 75;
        y = p->y + 3;
        extras_draw_track_title_row(p->g, x, y, p->other);
    }
}