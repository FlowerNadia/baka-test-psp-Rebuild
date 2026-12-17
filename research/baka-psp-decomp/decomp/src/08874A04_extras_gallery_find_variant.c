extern s32 extras_gallery_get_image_id(u8, u8, u8);
extern u8 extras_menu_state[];

s32 extras_gallery_find_variant(u8 a, u8 b, u8 c) {
    s32 i;
    s32 index;
    if (c < 12) {
        index = c;
    } else {
        index = 0;
    }
    for (i = 0; i < 12; i++) {
        s32 v = extras_gallery_get_image_id(a, b, (u8)index);
        if ((u16)v < 86) {
            extras_menu_state[0x25] = index;
            return v;
        }
        index++;
        if (index >= 12) {
            index = 0;
        }
    }
    extras_menu_state[0x25] = 0;
    return 0xFFFE;
}