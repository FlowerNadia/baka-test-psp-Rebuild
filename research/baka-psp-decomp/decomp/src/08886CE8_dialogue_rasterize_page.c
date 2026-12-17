typedef struct {
    u8 col;
    u8 row;
    u8 maxCol;
    u8 maxRow;
    s32 bufSize;
    u16 *ptr;
    s16 x;
    u8 color;
    u8 unkF;
    u8 mode;
    u8 indent;
    u8 pad[6];
} TextState;

extern TextState text_grid_state;

extern void memset(void *, s32, s32);
extern void dialogue_grid_newline(void);
extern s32 dialogue_parse_label(u16 *, u8, void *);
extern void text_wrap_grid_cursor(u8, u8);
extern s32 dialogue_rasterize_glyph(u16, void *, u8, u8);

u8 dialogue_rasterize_page(u16 *ptr, void *buf, void *arg2, u8 color) {
    if (ptr == NULL || buf == NULL || arg2 == NULL) {
        return 1;
    }

    memset(buf, 0, text_grid_state.bufSize);
    text_grid_state.x = 8;
    text_grid_state.color = color;
    text_grid_state.unkF = 0;

    while (1) {
        switch (*ptr) {
        case 0xFF30:
        case 0xFF31:
        case 0xFF68:
            ptr += 2;
            break;

        case 0xFF95:
            ptr += 4;
            break;

        case 0xFF96:
        case 0xFFFB:
        case 0xFFFD:
        case 0xFFFF:
            text_grid_state.ptr = ptr;
            return 1;

        case 0xFFFE:
            if (ptr[1] != 0xFF90) {
                dialogue_grid_newline();
            }
            ptr++;
            break;

        case 0xFF32:
        case 0xFF33:
            ptr += 3;
            break;

        case 0xFFF0:
            ptr += dialogue_parse_label(ptr, color, arg2) + 2;
            break;

        case 0xFF5E:
        case 0xFF5F:
            text_grid_state.ptr = ptr;
            text_grid_state.indent = 0;
            return 1;

        case 0xFF6F:
            text_grid_state.color = ptr[1];
            /* fallthrough */
        case 0xFF6E:
            ptr += 2;
            break;

        case 0xFF90: {
            u16 val = ptr[1];
            ptr += 2;
            if (val == 1) {
                text_grid_state.col = 0;
                text_grid_state.row++;
                text_wrap_grid_cursor(text_grid_state.maxCol, text_grid_state.maxRow);
            }
            while (*ptr != 0xFF8F) {
                ptr++;
            }
            ptr++;
            break;
        }

        default:
            if (*ptr == 0xFF4D) {
                ptr += 2;
            } else if (*ptr == 0xFF4C) {
                ptr += 1;
            } else {
                text_grid_state.indent = 0;
                ptr += dialogue_rasterize_glyph(*ptr, buf, 6, text_grid_state.color);
            }
            break;
        }
    }
}
