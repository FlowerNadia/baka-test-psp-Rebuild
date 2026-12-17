extern void gmo_mesh_unprepare_draw_list(s32 *, s32);

void gmo_mesh_clear_contents(s32 *p) {
    if (p) {
        gmo_mesh_unprepare_draw_list(p, 0xFFFF);
        p[0] = 0;
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
    }
}