typedef struct { u32 header[2]; s32 a, b; u64 offset; u32 rest[6]; } Info;
typedef struct { s32 kind; u8 pad[0x144]; u64 base; } __attribute__((may_alias)) Obj;
extern u64 cpk_get_toc_size(void *);
extern s32 cpk_get_sorted_flag(void *), cpk_toc_find_path_linear(void *, Info *, void *), cpk_toc_find_path_binary(void *, Info *, void *);
extern void cpk_rebase_entry_info(Obj *, Info *, void *);

void cpk_lookup_path_info(Obj *p, void *out, void *a) {
    Info v;
    s32 t;
    if (p->kind != 18) goto fail;
    if (!cpk_get_toc_size((u8 *)p + 40)) goto fail;
    if (cpk_get_sorted_flag((u8 *)p + 40))
        t = cpk_toc_find_path_binary((u8 *)p + 184, &v, a);
    else
        t = cpk_toc_find_path_linear((u8 *)p + 184, &v, a);
    if (t) {
        cpk_rebase_entry_info(p, &v, out);
    } else {
    fail:
        cpk_rebase_entry_info(p, 0, out);
    }
}