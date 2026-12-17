extern u8 dialogue_script_state[];
extern s32 (*D_0893C00C[])(void *, s32, s32);

s32 scenario_step_grid_intensity(u8 a) {
    s32 ret;
    void *p = dialogue_script_state + 0x1DA;
    if (a) {
        ret = D_0893C00C[18](p, 16, 255);
    } else {
        ret = D_0893C00C[19](p, 16, 0);
    }
    return ret != 0;
}
