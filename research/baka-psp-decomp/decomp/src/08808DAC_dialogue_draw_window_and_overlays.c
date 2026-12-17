typedef struct { s16 x, y; } Pos;
typedef struct {
    u8 pad[0x21e];
    u8 cur, p21f, state;
    u8 p221[0x2b0 - 0x221];
    s16 alpha;
    u8 p2b2[0x314 - 0x2b2];
    u8 saved;
    u8 p315[0x424 - 0x315];
    u16 fade[3];
} UI;
typedef struct {
    u8 pad[0x144];
    u8 enabled, p145, selected, count;
    u16 scroll;
} List;

extern UI dialogue_script_state;
extern List scenario_session;
extern s32 D_00FFFFFF;

void dialogue_update_slot0_image_status(s32);
void dialogue_overlay_noop(s32, u16);
void dialogue_draw_window_frame(s32, s32, u32);
void dialogue_draw_mode_indicator(void);
void dialogue_draw_slot0_crossfade(void);
void dialogue_draw_visible_grid(s32, u32, s32);
void dialogue_draw_sliding_label7(void);
void dialogue_draw_boxed_label21(void);
void backlog_draw(void);
void choice_draw(void);
void dialogue_window_scaled_size(s16 *, u16 *);
void render_set_vertex_depth(s32);
void dialogue_draw_stack_indicator(s16, s16, u32);
void dialogue_draw_grid(u8, u32, s16, s16, s32, s32);

void dialogue_draw_window_and_overlays(void) {
    Pos pos;
    s16 x;
    u16 alpha;
    s32 idx, i, step;
    u32 color;
    UI *base;

    if (dialogue_script_state.state == 1)
        return;
    if (dialogue_script_state.alpha) {
        s16 px, py;
        if (scenario_session.enabled) {
            dialogue_window_scaled_size(&x, &alpha);
            color = ((u32)alpha << 24) | 0x00FFFFFFU;
            render_set_vertex_depth(7);
            if (scenario_session.count < 3) {
                idx = 0;
            } else {
                idx = scenario_session.selected - 2;
                if (idx < 0)
                    idx += 3;
            }
            i = 0;
            base = &dialogue_script_state;
            if (i < scenario_session.count) {
                step = 84;
                do {
                    s32 selected;
                    UI *item;
                    px = x - 480;
                    py = i * 84 - scenario_session.scroll - 150;
                    selected = scenario_session.selected;
                    item = (UI *)(idx * 2 + (u32)base);
                    if (idx == selected)
                        dialogue_draw_stack_indicator(px, py, color);
                    if (scenario_session.scroll && i == 0) {
                        u32 a = (s32)(alpha * (step - scenario_session.scroll)) / step;
                        color = ((u32)a << 24) | 0x00FFFFFFU;
                        {
                            u32 half = (u32)a >> 1;
                            half &= 0xFFFF;
                            item->fade[0] = half;
                        }
                    } else {
                        u16 limit;
                        s32 next;
                        color = ((u32)alpha << 24) | 0x00FFFFFFU;
                        limit = (s32)alpha / 2;
                        next = item->fade[0] + 8;
                        item->fade[0] = next;
                        if ((u16)next >= limit)
                            item->fade[0] = limit;
                    }
                    dialogue_draw_grid(idx + 5, color, px, py, 0, 0);
                    idx++;
                    if (idx >= 3)
                        idx = 0;
                    i++;
                } while (i < scenario_session.count);
                goto save_pos;
            }
            goto after_draw;
        } else {
            color = ((u32)dialogue_script_state.alpha << 24) | 0x00FFFFFFU;
            dialogue_update_slot0_image_status(0);
            dialogue_overlay_noop(0, dialogue_script_state.alpha);
            dialogue_script_state.cur = dialogue_script_state.saved;
            dialogue_draw_window_frame(0, 0, color);
            dialogue_draw_mode_indicator();
            dialogue_draw_slot0_crossfade();
            dialogue_draw_visible_grid(0, color, 0);
            goto after_draw;
        }
    save_pos:
        pos.x = px;
        pos.y = py;
    after_draw:
        choice_draw();
    }
    dialogue_draw_sliding_label7();
    dialogue_draw_boxed_label21();
    backlog_draw();
}
