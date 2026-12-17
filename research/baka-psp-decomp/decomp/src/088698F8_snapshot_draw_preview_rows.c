extern void sprite_set_active_resource(s32);
extern void texture_bind_direct(void*,s32,s32);
extern void sprite_draw_tile_at(s32,s32,s16,s16,s32,s32);
typedef struct {u8 pad[0x20];u8 *p;} DrawGlobals;
extern DrawGlobals sprite_resource_table;
extern u8 snapshot_menu_state[];

void snapshot_draw_preview_rows(u8 a, s16 x, s16 y, s32 z) {
    s32 i, t, a3;
    if (a < 2 && snapshot_menu_state[a + 14] < 3) {
        sprite_set_active_resource(2);
        texture_bind_direct(sprite_resource_table.p + 12, 0, 0);
        a3 = a * 3;
        t = a3 * 0x120000;
        i = 0;
        do {
            sprite_draw_tile_at(0, t, (s16)(x + 78), y + 94 + i * 20, 65535, z);
            t += 0x120000;
            i++;
        } while (i < 2);
    }
}