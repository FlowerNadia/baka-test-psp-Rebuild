extern s32 ahx_bitreader_find_frame_sync(void *);
extern s32 ahx_read_frame_header(void *, void *);
extern s32 ahx_bitreader_has_bits(void *, s32);
extern void ahx_configure_subbands(void *, void *);
extern void ahx_read_bit_allocations(void *, void *, void *);
extern void ahx_read_scale_factors(void *, void *, void *, void *, void *);

s32 ahx_begin_frame(void *p) {
    void *h = *(void **)((char *)p + 0x1b0);
    s32 ret;

    if (!h) {
        return -1;
    }
    ret = ahx_bitreader_find_frame_sync(h);
    if (ret == -1) {
        return -1;
    }
    if (ret != 1) {
        return 1;
    }
    ret = ahx_bitreader_has_bits(*(void **)((char *)p + 0x1b0), 20);
    if (!ret) {
        return -1;
    }
    ret = ahx_read_frame_header(*(void **)((char *)p + 0x1b0), (char *)p + 0x1b8);
    if (ret < 0) {
        return -1;
    }
    ahx_configure_subbands((char *)p + 0x1b8, (char *)p + 0x1e8);
    ahx_read_bit_allocations(*(void **)((char *)p + 0x1b0), (char *)p + 0x1e8, (char *)p + 0x224);
    ahx_read_scale_factors(*(void **)((char *)p + 0x1b0), (char *)p + 0x1e8, (char *)p + 0x224, (char *)p + 0x324, (char *)p + 0x424);
    *((s8 *)p + 0x1a9) = 1;
    *(s32 *)((char *)p + 0x1ac) = 0;
    return 0;
}
