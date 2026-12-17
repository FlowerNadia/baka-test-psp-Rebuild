typedef struct { u16 a, b, c, d; } Entry;
typedef struct { u8 pad[0x260]; Entry e[1]; } Sub;
typedef struct { u8 pad[0xA0]; Sub sub; } Obj;

void aix_demux_get_song_fields(Obj *o, s32 i, s32 *b, s32 *c, s32 *d, s32 *e) {
    Sub *s = &o->sub;
    if (b) *b = s->e[i].a;
    if (c) *c = s->e[i].b;
    if (d) *d = s->e[i].c;
    if (e) *e = s->e[i].d;
}