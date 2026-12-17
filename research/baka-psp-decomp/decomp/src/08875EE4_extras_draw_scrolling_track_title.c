typedef struct {u8 pad[0x14d];u8 n;s16 scroll;u16 timer;u16 pad2;} Scroll;
extern Scroll extras_menu_state[];
extern void extras_draw_track_title_row(u8,s16,s16,s32);
extern void sprite_set_packed_uv(s32);
extern void sprite_set_tile_size(u16,s32);
extern void sprite_set_pos_color(s16,s16,s32,s32);
extern void sprite_draw_prepared_tile(void);
void extras_draw_scrolling_track_title(u8 a,s16 x,s16 yarg,s32 c){
    Scroll *p = &extras_menu_state[1];
    s32 n = p->n;
    s16 w, h;
    s16 capturedY = yarg;
    if (n < 14) {
        extras_draw_track_title_row(a, x, capturedY, c);
        return;
    }
    if (++p->timer >= 60) {
        p->timer = 60;
        if (++p->scroll >= n * 18 + 54) {
            p->scroll = 0;
        }
    }
    {
        s32 scroll = p->scroll;
        s16 y;
        w = n * 18 - scroll;
        if (w <= 0) h = 180 - w;
        else if (w >= 234) { w = 234; h = 0; }
        else h = 180 - w;
        y = (s16)capturedY;
        if (w > 0) {
            sprite_set_packed_uv(scroll);
            sprite_set_tile_size(w, 18);
            sprite_set_pos_color(x, y, 65535, c);
            sprite_draw_prepared_tile();
        }
        if (h > 0) {
            { s32 sum = x + w; a = 0; x = (s16)(sum + 54); sprite_set_packed_uv(a); }
            sprite_set_tile_size(h, 18);
            sprite_set_pos_color(x, y, 65535, c);
            sprite_draw_prepared_tile();
        }
    }
}