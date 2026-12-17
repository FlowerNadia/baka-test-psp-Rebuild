extern s32 ahx_sample_rates[][4];
extern s32 D_0896196C[][4];
extern s32 ahx_fetch_allocation_table(s32, void *);

void ahx_configure_subbands(s32 *p, s32 *q) {
    if (q[0] == 0) {
        if (p[7] == 3) {
            q[1] = 1;
        } else {
            q[1] = 2;
        }
    }
    if (p[1] == 2) {
        q[4] = ahx_fetch_allocation_table(0, q + 6);
    } else {
        q[4] = 32;
    }
    if (p[7] == 1) {
        q[5] = D_0896196C[p[1]][p[8]];
    } else {
        q[5] = q[4];
    }
    if (q[0] == 0) {
        q[2] = ahx_sample_rates[p[0]][p[4]];
    }
}
