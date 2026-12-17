typedef struct {
    u8 pad0[0x27];
    u8 cur;
    u8 pad28[0x108];
    u8 prevCur;
} SubState;

typedef struct {
    u8 pad0[0x2A8];
    SubState sub;
    u8 pad3D9[0x22B];
    u8 scrolling;
    u8 pad605[7];
    s8 dir;
    u8 frame;
} MenuState;

extern MenuState extras_menu_state;
extern s16 D_0893FCB0[5];
extern s16 D_0893FCBA[5];
extern s16 D_0893FCC4[5];

extern void extras_ending_draw_item(u8, u8, u8, s16, u16, u32);
extern u8 extras_offset_index(u8, s8, u8);

static inline s16 lerp12(s32 delta, s32 t) {
    return (delta * t) / 12;
}

static inline s16 get_delta_off(s32 byteOff) {
    return (s16)(extras_menu_state.dir > 0 ? *(s16 *)((u32)byteOff + (u32)D_0893FCBA) : -*(s16 *)((u32)byteOff + (u32)D_0893FCC4));
}

static inline s16 to_s16(s32 v) {
    return v;
}

void extras_draw_ending_list(u32 color) {
    SubState *sub = &extras_menu_state.sub;
    u32 rgb = color & 0x00FFFFFF;
    u8 cur = sub->cur;
    u8 alpha = (color & 0xFF000000) >> 24;
    u8 idx = extras_offset_index(cur, -2, 11);
    s32 i;
    s16 y;

    for (i = 0; i < 5; i++) {
        if (i != 2) {
            if (extras_menu_state.scrolling != 0) {
                s16 off = lerp12((s16)(extras_menu_state.dir > 0 ? D_0893FCBA[i] : -D_0893FCC4[i]), 12 - extras_menu_state.frame);
                y = D_0893FCB0[i] + off;
            } else {
                y = to_s16(D_0893FCB0[i]);
            }
            extras_ending_draw_item(i, idx, 0, y, 0, color);
        }
        idx = extras_offset_index(idx, 1, 11);
    }

    if (extras_menu_state.scrolling != 0) {
        s32 rem = 12 - extras_menu_state.frame;
        u32 colorOut = (((alpha * rem) / 12) << 24) | rgb;
        u32 colorIn = (((alpha * extras_menu_state.frame) / 12) << 24) | rgb;
        u8 edgeIdx = 2 - extras_menu_state.dir;
        s32 byteOff = edgeIdx + edgeIdx;
        s16 wOutTmp = (rem * 8) / 12;
        u16 widthOut = wOutTmp;
        u8 prevCur = sub->prevCur;
        s32 edgeMul;
        s16 edgeOff;
        s16 wInTmp;

        y = get_delta_off(byteOff);
        y = lerp12(y, rem) + (extras_menu_state.dir > 0 ? 0x20 : 0xB0);
        extras_ending_draw_item(edgeIdx, prevCur, 1, y, widthOut, colorOut);

        prevCur = sub->cur;
        if (extras_menu_state.dir > 0) {
            edgeIdx = extras_offset_index(prevCur, -2 - extras_menu_state.dir, 11);
            y = -0x24;
            edgeMul = extras_menu_state.frame * -0x44;
        } else {
            edgeIdx = extras_offset_index(prevCur, 2 - extras_menu_state.dir, 11);
            y = 0xF4;
            edgeMul = extras_menu_state.frame * 0x44;
        }
        edgeOff = edgeMul / 12;
        extras_ending_draw_item(5, edgeIdx, 0, y + edgeOff, 0, color);

        {
            s8 dir2 = extras_menu_state.dir;
            cur = 2;
            wInTmp = (extras_menu_state.frame * 8) / 12;
            widthOut = wInTmp;
            idx = sub->cur;
            y = lerp12((s16)(dir2 > 0 ? D_0893FCBA[cur] : -D_0893FCC4[cur]), 12 - extras_menu_state.frame) + 0x64;
        }
        extras_ending_draw_item(cur, idx, 1, y, widthOut, colorIn);
        extras_ending_draw_item(cur, sub->cur, 0, y, widthOut, colorOut);
    } else {
        extras_ending_draw_item(2, sub->cur, 1, D_0893FCB0[2], 8, color);
    }
}