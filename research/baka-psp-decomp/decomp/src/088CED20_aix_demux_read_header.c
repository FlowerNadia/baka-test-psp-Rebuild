typedef struct Buf {void *data; s32 size; s32 x,y;} Buf;
typedef struct Info {s32 kind; s32 value; u8 flag; u8 pad[7]; s32 count; u8 rest[12];} Info;
typedef struct Stream Stream;
typedef struct VT {u8 pad[24]; void (*get)(Stream*,s32,s32,Buf*); void (*put)(Stream*,s32,Buf*); void (*consume)(Stream*,s32,Buf*);} VT;
struct Stream {VT *vt;};
typedef struct Header {u8 pad0[0x10]; u8 unk10; u8 pad11[3]; s32 unk14; u8 pad18[0x200]; s32 *sub;} Header;
typedef struct Obj {
    u8 pad0;
    u8 state;
    u8 pad2[6];
    s32 pos;
    u8 padC[16];
    Stream *stream;
    u8 pad20[128];
    Header header;
    u8 pad2bc[0x64];
    s32 mode;
    s32 (*callback)(s32, void *);
    s32 arg;
} Obj;

extern s32 aix_parse_header(void *, s32, void *);
extern void adx_get_stream_info(void *, s32, Info *);
extern void sj_split_chunk(Buf *, s32, Buf *, Buf *);
extern void aixp_report_error(char *);
extern char D_0894F0E8[], D_0894F10C[];

void aix_demux_read_header(Obj *p) {
    Buf b, rest;
    Info info = {0};
    Header *header = &p->header;
    Stream *st = p->stream;
    s32 size;

    st->vt->get(st, 1, 0x1800, &b);
    size = aix_parse_header(b.data, b.size, header);
    if (size == -1) {
        st->vt->put(st, 1, &b);
        return;
    }
    if (size == -2) {
        st->vt->put(st, 1, &b);
        p->state = 4;
        return;
    }
    if (size == 0) {
        adx_get_stream_info(b.data, b.size, &info);
        if (info.kind != 1) {
            aixp_report_error(D_0894F10C);
            st->vt->put(st, 1, &b);
            p->state = 4;
            return;
        }
        *(s32 *)((u8 *)p + 0x2B0) = 1;
        header->sub[2] = info.count;
        p->mode = 1;
        *(u8 *)((u8 *)p + 0xB0) = info.flag;
        *(s32 *)((u8 *)p + 0xB4) = info.value;
    } else if (size != b.size) {
        aixp_report_error(D_0894F0E8);
        st->vt->put(st, 1, &b);
        p->state = 4;
        return;
    } else {
        p->mode = 0;
        if (p->callback != NULL) {
            if (p->callback(p->arg, header) < 0) {
                p->state = 4;
                st->vt->put(st, 1, &b);
                return;
            }
        }
    }
    sj_split_chunk(&b, size, &b, &rest);
    st->vt->consume(st, 0, &b);
    st->vt->put(st, 1, &rest);
    p->state = 2;
    p->pos += size;
}
