extern s32 ahx_bitreader_read(void *, s32);

s32 ahx_read_frame_header(void *r, s32 *p) {
    p[0] = ahx_bitreader_read(r, 1);
    p[1] = 4 - ahx_bitreader_read(r, 2);
    p[2] = ahx_bitreader_read(r, 1) == 0;
    p[3] = ahx_bitreader_read(r, 4);
    p[4] = ahx_bitreader_read(r, 2);
    p[5] = ahx_bitreader_read(r, 1);
    p[6] = ahx_bitreader_read(r, 1);
    p[7] = ahx_bitreader_read(r, 2);
    p[8] = ahx_bitreader_read(r, 2);
    p[9] = ahx_bitreader_read(r, 1);
    p[10] = ahx_bitreader_read(r, 1);
    p[11] = ahx_bitreader_read(r, 2);
    if (p[7] == 3 && p[8] == 0) {
        return 0;
    }
    return -1;
}
