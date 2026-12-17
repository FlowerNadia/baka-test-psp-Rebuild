typedef struct {s16 x,y;} Pair;
typedef struct {u8 pad[62];s16 id;f32 scale;u8 q[100];u8 data[4];} View;
typedef struct {u8 pad[3488];u16 id;} Global;
typedef struct {u8 *p;u32 q[3];} Record;
extern View board_scene_state;
extern Global scenario_session;
extern Record sprite_resource_table[];
extern Pair board_motion_get_draw_origin(void *),board_background_grid_size(s32),board_map_get_aux_pair(s32);
extern s32 board_point_in_padded_view(s32,s32,s32,s32);
extern void sprite_set_active_resource(s32);
extern void texture_bind_direct(void *,s32,s32);
extern void sprite_draw_centered_scale(f32,s32,s32,s32,s32,s32);

void board_draw_background_chunks(void) {
    Pair origin, dummy;
    s16 x;
    u16 dx, dy;
    s16 offx, offy;
    s32 id, i, j;

    if (board_scene_state.id == 255) {
        return;
    }
    origin = board_motion_get_draw_origin(board_scene_state.data);
    x = 0;
    {
        f32 s = board_scene_state.scale;
        f32 w = s * 512.0f;
        f32 d = w - 512.0f;
        f32 c272 = 272.0f;
        f32 fy = 0.5f;
        dx = (s32)w;
        id = (u8)scenario_session.id;
        dy = (s32)(s * 272.0f);
        offx = (s32)(d * fy);
        c272 = (s * 272.0f - c272) * fy;
        offy = (s32)c272;
    }
    dummy = board_map_get_aux_pair(id);
    for (i = 0; i < board_background_grid_size(id).x; i++) {
        s16 y = 0;
        for (j = 0; j < board_background_grid_size(id).y; j++) {
            s32 hit = board_point_in_padded_view((s16)(x + offx), (s16)(y + offy), 512, 272);
            s16 ny = y + dy;
            if (!hit) {
                y = ny;
            } else {
                s32 tile = (u16)(j + i * board_background_grid_size(id).y) + 79;
                sprite_set_active_resource(tile);
                texture_bind_direct(sprite_resource_table[tile].p + 12, 1, 1);
                sprite_draw_centered_scale(board_scene_state.scale, 0, (u16)(x - origin.x + offx), (u16)(y - origin.y + offy), 65535, -1);
                y = ny;
            }
        }
        x += dx;
    }
}