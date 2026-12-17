typedef struct DecodeInfo {
    s32 unk0;
    s32 rows;
    u8 pad[8];
    s32 cols;
    u8 gap[32];
    s16 masks[1];
} DecodeInfo;
extern u32 ahx_bitreader_read(void *, s32);

void ahx_read_scale_factors(void *stream, DecodeInfo *info, u32 active[2][32], u32 mode[2][32], u32 output[2][3][32]) {
    s32 cols = info->cols;
    s32 rows = info->rows;
    s32 i, j;
    s32 mask;

    if (active[0][0]) {
        mode[0][0] = ahx_bitreader_read(stream, 2);
    } else {
        mode[0][0] = 0;
    }
    mask = info->masks[mode[0][0]];
    for (i = 1; i < cols; i++) {
        if (active[0][i]) {
            u32 *p = (u32 *)(((u32)i << 2) + (u32)mode);
            *p = ahx_bitreader_read(stream, 2);
            *p ^= (mask & 3);
        }
        mask >>= 2;
    }
    for (i = cols; i < 32; i++) {
        for (j = 0; j < rows; j++) {
            mode[j][i] = 0;
        }
    }
    for (i = 0; i < cols; i++) {
        for (j = 0; j < rows; j++) {
            if (active[j][i]) {
                switch (mode[j][i]) {
                case 0:
                    output[j][0][i] = ahx_bitreader_read(stream, 6);
                    output[j][1][i] = ahx_bitreader_read(stream, 6);
                    output[j][2][i] = ahx_bitreader_read(stream, 6);
                    break;
                case 1:
                    output[j][0][i] = output[j][1][i] = ahx_bitreader_read(stream, 6);
                    output[j][2][i] = ahx_bitreader_read(stream, 6);
                    break;
                case 2:
                    output[j][0][i] = output[j][1][i] = output[j][2][i] = ahx_bitreader_read(stream, 6);
                    break;
                case 3:
                    output[j][0][i] = ahx_bitreader_read(stream, 6);
                    output[j][1][i] = output[j][2][i] = ahx_bitreader_read(stream, 6);
                    break;
                }
            } else {
                output[j][0][i] = output[j][1][i] = output[j][2][i] = 63;
            }
        }
    }
    for (i = cols; i < 32; i++) {
        for (j = 0; j < rows; j++) {
            output[j][0][i] = output[j][1][i] = output[j][2][i] = 63;
        }
    }
}