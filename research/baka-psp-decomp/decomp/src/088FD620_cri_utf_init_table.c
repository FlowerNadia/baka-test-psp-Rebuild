typedef u16 alias_u16 __attribute__((may_alias));
typedef u32 alias_u32 __attribute__((may_alias));
typedef struct { u32 a, b, c; } Config;
typedef struct { u8 pad[10]; u16 index; u8 rest[28]; } Column;
typedef struct {
    u32 ops;
    Config config;
    s32 arg8;
    alias_u32 base;
    u32 size;
    alias_u32 rows, strings, name, blob;
    alias_u16 columns, width;
    alias_u32 rowcount;
    Column *col;
    s32 a, b, c, d, e, f, g, h;
    u32 arg1, arg4;
} Utf;
typedef struct {
    alias_u16 flags;
    alias_u16 name;
    alias_u32 rows, strings, blob;
    alias_u16 cols;
    alias_u16 width;
    alias_u32 count;
} Header;
extern char D_08954EE4[], D_08954F40[], D_08954F74[], D_08954F80[];
extern char *D_08AE7BD8;
extern void *memset(void *, s32, u32);
extern void cri_report_error(s32, char *), cri_report_error_code(s32, char *, s32);
extern s32 cri_utf_read_chunk_prefix(u32, u32 *), cri_utf_read_table_header(u32, void *), cri_utf_parse_column(Utf *, u32, Column *);
extern u16 cri_utf_compute_column_offset(Utf *, u32);

Utf *cri_utf_init_table(Utf *p, u32 arg1, s32 unused, Column *cols, u32 arg4, u32 buf, u32 length, Config *cfg, s32 arg8) {
    u32 iff[2];
    Header hdr;
    u32 cur;
    u32 i;
    register u32 magic;
    D_08AE7BD8 = D_08954EE4;
    memset(p, 0, 0x60);
    p->arg1 = arg1;
    p->arg4 = arg4;
    p->config = *cfg;
    p->arg8 = arg8;
    p->ops = (u32)&p->config;
    magic = 0x40555446;
    cur = buf;
    cur += cri_utf_read_chunk_prefix(cur, iff);
    if (iff[0] != magic) { cri_report_error(0, D_08954F40); return 0; }
    if (length < iff[1] + 8) { cri_report_error(0, D_08954F80); return 0; }
    p->size = iff[1];
    p->base = cur;
    cur += cri_utf_read_table_header(cur, (void *)&hdr);
    p->rows = p->base + hdr.rows;
    p->strings = p->base + hdr.strings;
    p->name = p->base + hdr.name;
    p->blob = p->rows + hdr.blob;
    p->columns = hdr.cols;
    p->width = hdr.width;
    p->rowcount = hdr.count;
    p->col = cols;
    if (!cols) { cri_report_error_code(0, D_08954F74, -3); return 0; }
    for (i = 0; i < p->columns; i++) {
        cur += cri_utf_parse_column(p, cur, &p->col[i]);
        p->col[i].index = cri_utf_compute_column_offset(p, i);
    }
    p->a = -1; p->b = 0; p->c = -1; p->d = 0; p->e = -1; p->f = 0; p->g = -1; p->h = 0;
    return p;
}
