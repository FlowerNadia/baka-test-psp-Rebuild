typedef struct {u8 pad[0x58];s16 alpha,shade;u8 a,screen,mode,b,selected,c,extra;u8 tail[13];s32 resource;} Menu80;
typedef struct {u16 id;s16 x;u8 pad[4];} Item80;
typedef struct {u8 pad[0x14];s16 x,y;u8 gap[4];Item80 item[8];} Layout80;
extern Menu80 system_menu_work;
extern Layout80 system_menu_layouts[2];
extern struct {u8 pad[0x14];void (*draw)(u8,s32,s32);} window_api;
extern struct {s32 obj;u8 pad[0x2c];s32 obj3;} sprite_resource_table;
extern u8 D_08AD9F48[8],D_00FFFFFF[],D_009898FD[];
extern void render_set_vertex_depth(u16);
extern void solid_rect_begin(s32,s32,u8*);
extern void solid_rect_draw_xywh(s32,s32,s32,s32,s32);
extern void dialog_bar_noop(s32);
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(s32,s32,s32);
extern void texture_bind_direct(s32,s32,s32);
extern void dialog_bar_draw_at(s32,s16,s16,s32,s32,s32);
extern void sprite_draw_id_at(u16,s16,s16,s32,s32);
extern u16 sprite_get_x_advance(u16);
extern void sprite_dialog_draw(void);

static inline void drawItems80(Layout80 *layout, s32 five) {
    s32 full, half, i, alpha, entryColor;
    s16 y, x;
    u16 id;
    u8 *disabled;
    u32 mask;
    y = layout->y;
    full = system_menu_work.alpha & 65535;
    half = (system_menu_work.alpha >> 1) & 65535;
    i = 0;
    disabled = D_08AD9F48;
    do {
        id = layout->item[i].id;
        if (id < 6) {
            alpha = full;
            if (*(u8 *)(i + (s32)disabled)) alpha = half;
            entryColor = (alpha & 65535) << 24;
            mask = 0xffffff;
            if (i == system_menu_work.selected) mask = 0x9898fd;
            entryColor |= mask;
            x = (s16)(layout->x + layout->item[i].x);
            sprite_draw_id_at(id, x, y, 65535, entryColor);
            id = layout->item[i].id;
            if (id == 4 || id == five)
                sprite_draw_id_at(6, (s16)(x + sprite_get_x_advance(id)), y, 65535, entryColor);
            y += 24;
        }
        i++;
    } while (i < 8);
}

void system_menu_draw_overlay(void) {
    Layout80 *layout;
    s32 color, width;
    s32 x, yy;
    if (system_menu_work.mode < 2 && system_menu_work.alpha != 0) {
        render_set_vertex_depth(system_menu_work.resource & 65535);
        color = (system_menu_work.alpha << 24) | (s32)D_00FFFFFF;
        layout = &system_menu_layouts[system_menu_work.mode];
        solid_rect_begin(system_menu_work.shade << 24, 65535, D_00FFFFFF);
        solid_rect_draw_xywh(0, 0, 480, 272, system_menu_work.resource);
        window_api.draw(system_menu_work.screen, color, 9);
        if (!system_menu_work.extra) dialog_bar_noop(0);
        x = (s16)(layout->x + layout->item[system_menu_work.selected].x - 4);
        width = ((240 - x) * 2 - 24) & 65535;
        yy = (s16)(layout->y + system_menu_work.selected * 24 - 4);
        sprite_set_active_resource(0);
        texture_bind_with_offsets(sprite_resource_table.obj + 12, 0, 0);
        dialog_bar_draw_at(0, x, yy, width, 65535, color);
        sprite_set_active_resource(3);
        texture_bind_direct(sprite_resource_table.obj3 + 12, 0, 0);
        drawItems80(layout, 5);
        if (system_menu_work.extra) sprite_dialog_draw();
    }
}
