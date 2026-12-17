extern u16 choice_row_scratch[];
typedef struct { u8 pad[0xc94]; s32 address; } TextGlobalAE;
extern TextGlobalAE dialogue_script_state;
extern s32 font18_bitmap_base;
extern void (*font_dispatch[])(u16, s32, s32, u8, s32);
extern void text_capture_next_row(void), text_capture_append_glyph(void);
extern void *memset(void *, s32, u32);
typedef struct { u16 code; } InputAE;

s32 choice_render_centered_row(InputAE *input, u8 color, s32 arg2, s32 arg3) {
    s32 width = arg2 & 255, row = arg3 & 255;
    u16 *src = (u16 *)input;
    u8 saved;
    u16 *dst = choice_row_scratch;
    u16 *next;
    u16 code;
    s32 address, offset;

    memset(choice_row_scratch, 0, 64);
    saved = color;
    if (input->code != 65535) {
    copy:
        if (width < 31) {
            *dst = *src;
            src++;
            dst++;
            if (*src != 65535)
                goto copy;
        }
    }
    *dst = 65535;
    offset = (20 - width) * 9;
    address = dialogue_script_state.address + (row * 0x2400 + offset) / 2;
    dst = choice_row_scratch;
    width = 0;
    while ((code = *dst) != 65535) {
        if (code == 0xff4d) {
            dst += 2;
            goto next;
        }
        next = dst + 1;
        if (code == 0xff4c) {
            dst = next;
            goto next;
        }
        if (row < 4)
            text_capture_append_glyph();
        code = *dst;
        dst = next;
        font_dispatch[1](code, font18_bitmap_base, address, saved, 512);
        width = (width + 1) & 255;
        address += 9;
        if (width >= 20) {
            text_capture_next_row();
            return width & 255;
        }
    next:;
    }
    text_capture_next_row();
    return width & 255;
}
