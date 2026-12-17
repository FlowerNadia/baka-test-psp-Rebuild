typedef struct InfoCF {u32 a;u8 b[4];u32 x8,xc,x10;f32 x14,x18;u32 x1c,x20,x24;} InfoCF;
typedef struct PairCF {s16 x,y;} PairCF;
typedef struct StateCF {u8 pad[0x54];u8 *p;} StateCF;
extern StateCF board_scene_state;
extern u8 board_player_table[],D_003C00C8;
extern PairCF board_route_arrow_offsets[];
extern struct {void *a[3];f32 (*f)(u8);} D_0893C00C;
extern InfoCF *items_get_or_default(void*,u8);
extern s32 board_player_has_any_flags(InfoCF*,s32);
extern void sprite_draw_x_advance_at(s32,s32,s32,s32,s32,u32);
extern void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,u32);
extern void sprite_draw_id_at(s32,s32,s32,s32,u32);
extern s32 board_collect_neighbors(u8,u8,u8*);
extern s32 board_direction_between_tiles(u8,u8);
extern void sprite_draw_centered_scaled_uv(s32,void*,s32,s32,u32,f32);
extern void sprite_draw_tile_at(s32,void*,s16,s16,s32,u32);

void board_draw_route_arrows(u8 arg0,s16 x,s16 y,u32 color){
    InfoCF info = *items_get_or_default(board_player_table, arg0);
    PairCF pos;
    u8 ids[4];
    struct {PairCF *table; volatile u8 count;} meta;
    s32 i, id, total, limit;
    void *sprite;
    if (board_scene_state.p && board_player_has_any_flags(&info, 8)) {
        sprite_draw_x_advance_at(176,480,0,0,65535,color);
        sprite_draw_x_advance_at(177,480,0,202,65535,color);
        sprite_draw_horizontal_strip_at(115,270,217,92,65535,color);
        sprite_draw_id_at(30,288,216,65535,color);
        sprite_draw_id_at(83,328,220,65535,color);
        sprite_draw_horizontal_strip_at(115,252,235,110,65535,color);
        sprite_draw_id_at(32,270,234,65535,color);
        sprite_draw_id_at(82,294,238,65535,color);
        total = board_collect_neighbors(info.b[1], info.b[2], ids);
        meta.count = total;
        i = 0;
        if (i < total) {
            meta.table = board_route_arrow_offsets;
            do {
                id = board_direction_between_tiles(info.b[1], ids[i]);
                pos = *(PairCF*)(id*4+(u32)meta.table);
                sprite = (void*)(id*0x120000+(u32)&D_003C00C8);
                if (info.b[3] == id) {
                    f32 scale = D_0893C00C.f(board_scene_state.p[7]) + 1.0f;
                    sprite_draw_centered_scaled_uv(261, sprite, (x+pos.x)&65535, (y+pos.y)&65535, color, scale);
                } else {
                    sprite_draw_tile_at(261, sprite, (s16)(x+pos.x), (s16)(y+pos.y), 65535, color);
                }
                limit = meta.count;
                i++;
            } while (i < limit);
        }
    }
}
