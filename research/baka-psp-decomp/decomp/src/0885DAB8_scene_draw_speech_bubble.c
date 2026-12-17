typedef struct {u8 pad[8];u8 state0,state1;u8 pad2[10];s16 voice0,voice1;} UI;
extern UI board_reaction_state;
extern void scene_scale_color_alpha(u32*,s32,s16);
extern void sprite_tile_set_pos_color(s32,s32,u16,u32);
extern void sprite_tile_draw_id(u16,s32,s32);
extern void sprite_draw_x_advance_at(u16,s32,s32,s32,u16,u32);

void scene_draw_speech_bubble(u8 which, s32 arg) {
    u32 color;
    s32 x, y, x2, x3, id, state, side;
    s32 tmp = arg;
    if (which == 0 || which == 5) {
        y = 0;
        x2 = 0;
        x3 = 0;
        id = 0x195;
        side = tmp;
        if (which == 0) {
            scene_scale_color_alpha(&color, side, board_reaction_state.voice0);
            state = board_reaction_state.state0;
            side = 0;
            switch (state) {
                case 0: x = 172; x3 = 192; x2 = 306; y = 68; break;
                case 1: id = 347; x = 144; y = 52; break;
                case 2: id = 348; x = 168; y = 56; break;
                default: return;
            }
        } else {
            scene_scale_color_alpha(&color, side, board_reaction_state.voice1);
            state = board_reaction_state.state1;
            side = 1;
            switch (state) {
                case 0: x = 288; x3 = 174; x2 = 148; y = 172; break;
                case 1: id = 347; x = 128; y = 156; break;
                case 2: id = 348; x = 144; y = 160; break;
                default: return;
            }
        }
        if (state == 0) {
            sprite_tile_set_pos_color(x, y, 65535, color);
            sprite_tile_draw_id(349, side, 0);
            sprite_draw_x_advance_at(350, 114, x3, y, 65535, color);
            sprite_tile_set_pos_color(x2, y, 65535, color);
            sprite_tile_draw_id(351, side, 0);
        } else {
            sprite_tile_set_pos_color(x, y, 65535, color);
            sprite_tile_draw_id((u16)id, side, 0);
        }
    }
}