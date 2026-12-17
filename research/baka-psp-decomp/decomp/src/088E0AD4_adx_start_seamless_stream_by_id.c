extern void adxt_start_filename_loop(void *, char *);
extern void crifs_format_id_path(char *, u16, char *, s32);

void adx_start_seamless_stream_by_id(void *p, char *a, u16 id) {
    char buf[256];
    crifs_format_id_path(a, id, buf, 256);
    adxt_start_filename_loop(p, buf);
}
