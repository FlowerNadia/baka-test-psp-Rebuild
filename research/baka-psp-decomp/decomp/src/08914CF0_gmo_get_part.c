typedef struct { u8 pad[0x1C]; s32 *b; u8 pad20[0x10]; s32 nb; } Obj;
s32 gmo_get_part(Obj *p, s32 i) {
    s32 r;
    i &= 0xfff;
    r = 0;
    if (p) {
        s32 v = 0;
        if (i < p->nb) v = p->b[i];
        r = v;
    }
    return r;
}
