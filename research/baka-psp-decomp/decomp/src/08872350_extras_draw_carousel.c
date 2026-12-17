typedef struct {
    u8 pad0[0x5DD];
    u8 id;
    u8 next;
    u8 pad1[0x1F];
    s16 alpha;
    u8 pad2[6];
    u8 selected;
    u8 active;
    s16 shift;
    s16 delta;
    s8 dir;
    u8 tick;
    u8 pad3[6];
    f32 oldScale;
    f32 newScale;
} SelectState;

typedef struct {
    u8 *ptr;
    u32 pad[3];
} ResEntry;

extern SelectState extras_menu_state;
extern ResEntry sprite_resource_table[];
extern u8 D_00FFFFFF[];

extern void render_set_vertex_depth(s32);
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void *, s32, s32);
extern void texture_draw_strip_480_tinted(s32);
extern void extras_draw_carousel_effects(void);
extern void extras_draw_carousel_caption(u32);
extern void extras_draw_carousel_center_effect(u32);
extern u8 extras_offset_index(u8, s32, s32);
extern void extras_draw_carousel_card(s32, s32, u8, s16, s16, s16, u32, f32);

void extras_draw_carousel(void) {
    u32 color = (extras_menu_state.alpha << 24) | (u32)&D_00FFFFFF;
    s16 shift;
    s16 x;
    s16 y;
    u8 idx;
    s32 i;

    render_set_vertex_depth(2);
    sprite_set_active_resource(21);
    texture_bind_with_offsets(sprite_resource_table[21].ptr + 0xC, 0, 0);
    texture_draw_strip_480_tinted(-1);
    render_set_vertex_depth(3);
    sprite_set_active_resource(24);
    texture_bind_with_offsets(sprite_resource_table[24].ptr + 0xC, 0, 0);
    extras_draw_carousel_effects();
    extras_draw_carousel_caption(color);
    extras_draw_carousel_center_effect(color);

    shift = 0;
    if (extras_menu_state.active != 0) {
        shift = extras_menu_state.shift;
    }

    x = shift - 56;
    y = 108;
    idx = extras_offset_index(extras_menu_state.id, -2, 4);
    for (i = 0; i < 5; i++) {
        extras_draw_carousel_card(72, 39, idx, x, y, -8, color, 0.78f);
        x += 120;
        idx = extras_offset_index(idx, 1, 4);
    }

    if (extras_menu_state.active != 0) {
        s32 tick;
        u32 tint1;
        s16 dy;
        u32 tint2;
        s32 step;
        s16 x2;
        extras_draw_carousel_card(72, 39, extras_menu_state.selected, (s16)(extras_menu_state.delta + shift), 108, -8, color, 0.78f);

        tick = extras_menu_state.tick;
        tint1 = (((extras_menu_state.alpha * tick) / 16) << 24) | (u32)&D_00FFFFFF;
        dy = ((16 - tick) * -8) / 16;
        extras_draw_carousel_card(0, 38, extras_menu_state.id, (s16)(shift + 184), 108, dy, tint1, extras_menu_state.newScale);

        tick = extras_menu_state.tick;
        tint2 = (((extras_menu_state.alpha * (16 - tick)) / 16) << 24) | (u32)&D_00FFFFFF;
        step = 120;
        if (extras_menu_state.dir > 0) {
            step = -120;
        }
        x2 = shift + step;
        dy = (tick * -8) / 16;
        extras_draw_carousel_card(0, 38, extras_menu_state.next, (s16)(x2 + 184), 108, dy, tint2, extras_menu_state.oldScale);
    } else {
        extras_draw_carousel_card(0, 38, extras_menu_state.id, 184, 108, 0, color, 1.0f);
    }
}
