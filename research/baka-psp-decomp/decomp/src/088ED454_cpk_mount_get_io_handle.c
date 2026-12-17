typedef struct {
    s32 pad;
    s32 h;
    u8 gap[0x138];
    s32 value;
} ED454;

extern s32 cri_loader_get_io_handle(s32, s32 *);

s32 cpk_mount_get_io_handle(ED454 *p) {
    s32 ret;
    s32 *out = &p->value;
    if (*out != 0) {
        ret = *out;
        goto done;
    }
    if (p->h == 0) {
        ret = 0;
        goto done;
    }
    if (cri_loader_get_io_handle(p->h, out) == -1) {
        ret = 0;
    } else {
        ret = p->value;
    }
done:
    return ret;
}
