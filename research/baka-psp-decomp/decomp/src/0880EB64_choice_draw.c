extern void choice_draw_text_row(u8,s16,s16,u16);
extern void choice_draw_row_frame(u8,s32,s16,s16,u16);
extern s16 D_08930A60[];
extern void (*D_08957918)(u8,s16*,s16*);
typedef struct {
    u8 pad0[0x5E];
    struct { s16 value; u8 pad[0x12]; } entries[7];
    u8 pad1[0xF0 - 0x5E - 7 * 0x14];
    s16 selected;
    u8 pad2[0xFC - 0xF2];
    s8 count;
    s8 flag;
    u8 pad3[0x2B0 - 0xFE];
    s16 scale;
} MenuState;
extern MenuState dialogue_script_state;

void choice_draw(void) {
    struct { s16 x, y; } pos;
    u16 alpha = 0;
    s32 i = 0, j;
    if (dialogue_script_state.count != 0) {
        pos.x = 32;
        pos.y = D_08930A60[(u8)dialogue_script_state.count];
        j = 0;
        for (i = 0; i < dialogue_script_state.count; i++, j++) {
            s16 ox = pos.x;
            s16 oy = pos.y;
            if (dialogue_script_state.entries[i].value > 0) {
                s32 flag = 0;
                s16 px = 0, py = 0;
                s32 color = 0;
                D_08957918((u8)j, &pos.x, &pos.y);
                color = 26;
                flag = dialogue_script_state.flag;
                alpha = (dialogue_script_state.entries[i].value * dialogue_script_state.scale) / 255;
                px = pos.x;
                py = pos.y;
                if (flag) {
                    if (i == dialogue_script_state.selected) color = 23;
                }
                choice_draw_row_frame(i, color, px, py, alpha);
                choice_draw_text_row(i, pos.x, pos.y, alpha);
            }
            pos.x = ox;
            pos.y = oy + 52;
        }
    }
}
