extern void sprite_set_active_resource(s32);
extern void sprite_draw_tile_at(u16,s32,s32,s32,s32,s32);
extern void texture_bind_with_offsets(s32,s32,s32);
extern struct {u8 pad[0x6c0];s32 obj;} sprite_resource_table;
extern u8 D_00048000[];
extern u8 *asset_shared_scratch;

void setup_draw_help_rows(s16 x, s16 y, s16 dy, s16 size, s32 pos, s32 arg5, u8 start, u8 end) {
    s32 i, j, p, limit;
    s16 xx, mode;
    u8 *data;
    u8 last;

    data = asset_shared_scratch + (s32)D_00048000;
    mode = (size != 14) ? 1 : 0;
    sprite_set_active_resource(0x6c);
    texture_bind_with_offsets(sprite_resource_table.obj + 12, 1, 1);
    last = end;
    if (last == 255) last = data[1];
    {
        s32 n = (s16)last;
        s32 available = data[1];
        if (available < n) limit = (s16)available;
        else limit = (s16)n;
    }
    y--;
    for (i = start; i < limit; i++) {
        p = pos + (size << 16) * i;
        xx = x - 1;
        for (j = 0; j < data[4 + i]; j++) {
            sprite_draw_tile_at(mode, p, xx, y, 65535, arg5);
            p += size;
            xx += size - 2;
        }
        y += dy;
    }
}