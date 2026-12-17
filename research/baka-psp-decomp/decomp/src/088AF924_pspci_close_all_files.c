typedef struct { s32 fd; s32 pad; } FileEnt;
typedef struct { FileEnt *base; u32 count; u32 offset; u32 stride; } FileTable;
extern FileTable pspci_preopen_table;
extern char D_0894BF64[],D_0894BF88[],D_0894BFA8[];
extern s32 pspci_build_path(void*,char*);
extern s32 sceIoClose(s32);
extern s32 adx_output_log_unless_mode_two(char*,...);
extern void pspci_reset_preopen_table(void);
s32 pspci_close_all_files(void)
{
    char name[256];
    FileEnt *base = pspci_preopen_table.base;
    u32 i, count, closed = 0;
    if (base == 0)
        return 0;
    count = pspci_preopen_table.count;
    for (i = 0; i < count; i++) {
        char *p = (char *)base + (pspci_preopen_table.offset * 8 + i * (pspci_preopen_table.stride + 1));
        pspci_build_path(p, name);
        if (*p) {
            if (sceIoClose(base[i].fd) < 0)
                adx_output_log_unless_mode_two(D_0894BF64, name);
            else {
                closed++;
                adx_output_log_unless_mode_two(D_0894BF88, name);
            }
        }
    }
    adx_output_log_unless_mode_two(D_0894BFA8, closed);
    pspci_reset_preopen_table();
    return 1;
}
