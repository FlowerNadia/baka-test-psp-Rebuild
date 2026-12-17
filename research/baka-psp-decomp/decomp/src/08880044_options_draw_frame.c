typedef struct {
    u8 p[0xb0];
    u8 state;
    u8 p1;
    u8 kind;
    u8 p2[0x13];
    s16 alpha;
    s16 y;
    s16 x;
    u8 p3[0x12];
    s16 fade;
} Fade27;

extern Fade27 options_scene_state;
extern struct {
    u8 p[0x45];
    u8 mode;
} game_runtime_flags;
extern struct {
    u8 p[0x110];
    u8 *resource;
} sprite_resource_table;

void render_set_vertex_depth(s32);
void sprite_set_active_resource(s32);
void texture_bind_with_offsets(void *, s32, s32);
void sprite_draw_id_at(s32, s32, s32, s32, s32);
void scenario_draw_frame(void);
void options_next_row_y(u8, s16, s16, u16);
void options_draw_voice_overlay(u16);

void options_draw_frame(void) {
    if (options_scene_state.state && (game_runtime_flags.mode || options_scene_state.state != 5)) {
        options_scene_state.alpha = 255 - options_scene_state.fade;
        if (!game_runtime_flags.mode) {
            render_set_vertex_depth(2);
            sprite_set_active_resource(17);
            texture_bind_with_offsets(sprite_resource_table.resource + 12, 0, 0);
            sprite_set_active_resource(0);
            sprite_draw_id_at(20, 0, 0, 65535, -1);
        } else {
            scenario_draw_frame();
        }
        options_next_row_y(options_scene_state.kind, options_scene_state.y, options_scene_state.x, options_scene_state.alpha);
        options_draw_voice_overlay(options_scene_state.fade);
    }
}
