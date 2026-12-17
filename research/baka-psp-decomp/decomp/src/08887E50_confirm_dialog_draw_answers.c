typedef struct { u8 pad[0x60]; u8 selected; } SelectState;
typedef struct { u8 pad[0x40]; u8 *sprite; } SpriteState;
extern SelectState sprite_dialog_state;
extern SpriteState sprite_resource_table;
extern u8 D_9898FD[], D_FFFFFF[], D_009898FD[], D_00FFFFFF[];
void sprite_bind_resource_00(s32);
void dialog_bar_noop(s32);
void sprite_set_active_resource(s32);
void dialog_bar_draw_at(s32, s32, s16, s32, s32, s32);
void sprite_draw_id_at(u16, s16, s16, s32, s32);
void texture_bind_direct(void *, s32, s32);

void confirm_dialog_draw_answers(s16 x, s16 y, s32 color) {
    s32 pos;
    s32 c;
    s32 col;
    s32 alpha;
    if (sprite_dialog_state.selected) {
        pos = (s16)(x + 96);
    } else {
        pos = (s16)(x - 4);
    }
    sprite_bind_resource_00(0);
    dialog_bar_noop(1);
    dialog_bar_draw_at(1, pos, (s16)(y - 4), 32, 65535, color);
    sprite_set_active_resource(4);
    texture_bind_direct(sprite_resource_table.sprite + 12, 0, 0);
    alpha = color & 0xFF000000;
    c = (s32)D_9898FD;
    if (sprite_dialog_state.selected) {
        c = (s32)D_FFFFFF;
    }
    sprite_draw_id_at(18, x, y, 65535, alpha | c);
    col = color;
    alpha = col & 0xFF000000;
    col = (s32)D_00FFFFFF;
    if (sprite_dialog_state.selected) {
        col = (s32)D_009898FD;
    }
    c = alpha | col;
    sprite_draw_id_at(19, (s16)(x + 100), y, 65535, c);
}
