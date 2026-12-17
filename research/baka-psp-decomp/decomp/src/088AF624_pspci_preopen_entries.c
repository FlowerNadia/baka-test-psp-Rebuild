typedef struct {
    s32 fd;
    s32 size;
} Entry;

typedef struct {
    u8 *base;
    s32 count;
    s32 limit;
    s32 width;
} FileTable;

extern FileTable pspci_preopen_table;
extern s32 D_0895E368;
extern char D_0894BEC8[], D_0894BEE0[], D_0894BF0C[], D_0894BF40[];
extern void *memset(void *, s32, u32);
extern void pspci_build_path(void *, char *);
extern s32 pspci_classify_device(char *);
extern s32 pspci_open_with_umd_retry(char *, s32, s32, s32);
extern s32 pspci_measure_and_rewind(s32);
extern void adx_log_mode_zero(char *, ...);
extern void adx_output_log_unless_mode_two(char *, ...);

s32 pspci_preopen_entries(Entry *arg0, s32 arg1) {
    char name[256];
    s32 opened = 0;
    s32 errors = 0;
    s32 i;

    memset(name, 0, sizeof(name));
    if (arg1 > 40) {
        arg1 = 40;
    }
    for (i = 0; i < arg1; i++) {
        Entry *e = &arg0[i];
        char *p = (char *)arg0 + (pspci_preopen_table.limit * 8 + i * (pspci_preopen_table.width + 1));
        pspci_build_path(p, name);
        if (*p != 0) {
            s32 fd = pspci_open_with_umd_retry(name, 1, D_0895E368, pspci_classify_device(name));
            if (fd < 0) {
                adx_log_mode_zero(D_0894BF40, name);
                errors++;
            } else {
                e->fd = fd;
                opened++;
                e->size = pspci_measure_and_rewind(fd);
                adx_log_mode_zero(D_0894BF0C, name, e->fd, e->size);
            }
        }
    }
    adx_log_mode_zero(D_0894BEC8, opened);
    if (errors > 0) {
        adx_output_log_unless_mode_two(D_0894BEE0, 10);
    }
    return opened;
}
