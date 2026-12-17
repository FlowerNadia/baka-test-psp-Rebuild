typedef struct RenderCD {u8 p0[16];s16 alpha;u8 p18[127];u8 id;u8 flagA;u8 flagB;u8 p148[8];u8 arrow;u8 idB;u8 p158[1];s8 direction;u8 p160[12];u16 fadeA;u16 fadeB;u8 p176[22];u16 fade;u8 p200[1316];s32 offset;} RenderCD;
extern RenderCD setup_scene_state;
extern struct {u8*resource;u8 p[12];} sprite_resource_table[113];
typedef struct {s16 x,y;} PosCD;
extern PosCD setup_stage_info_frame_xy[9];extern u16 setup_stage_info_frame_widths[9],setup_stage_info_frame_heights[9];
extern void render_set_vertex_depth(s32),sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_id_at(u16,s16,s16,u16,u32),sprite_draw_id_uv_offset_at(u16,u32,s16,s16,u16,u32),sprite_draw_resized_at(u16,u16,u16,s16,u16,u32);
extern void solid_rect_begin(u32,u16),solid_rect_draw_xywh(u16,s16,s16,s32,s32),sprite_draw_tiled_strip_at(u16,s16,s16,s16,u16,u32);
extern void setup_draw_stage_carousel(void),setup_draw_stage_legend(void),setup_draw_stage_minimap(void),ui_counter_step_wrap_or_bounce(s32*);
extern s32 setup_stage_heading_length(u8);
extern void setup_draw_help_rows(s16,s16,s16,s16,s32,u32,s32,s32);
extern u8 D_00FFFFFF[];

void setup_draw_stage_panel(void) {
    s32 sp0;
    PosCD *var_16;
    s32 temp_23;s16 center;
    s32 temp_4;
    s32 var_16_3;
    s32 var_16_4;
    s32 var_17;
    s16 var_23;
    u16 *var_18;
    u16 *var_19;
    u32 col;
    u32 var_16_2;
    u32 var_22;
    RenderCD *p;

    temp_4 = setup_scene_state.alpha;
    if (temp_4 != 0) {
        temp_4 &=255;
        sp0 = temp_4;
        col = (temp_4 << 0x18) | (u32)D_00FFFFFF;
        render_set_vertex_depth(5);
        sprite_set_active_resource(0);
        texture_bind_with_offsets(sprite_resource_table->resource + 0xC, 1, 1);
        sprite_draw_id_at(0x1FU, 0x11E, 0x12, 0xFFFFU, col);
        sprite_draw_id_at(0x20U, 0x156, 0x12, 0xFFFFU, col);
        setup_draw_stage_carousel();
        var_17 = 0;
        var_19 = setup_stage_info_frame_widths;
        var_18 = setup_stage_info_frame_heights;
        var_16 = setup_stage_info_frame_xy;
        do {
            sprite_draw_resized_at((var_17 + 0x11) & 0xFFFF, *var_19, *var_18, var_16->x, var_16->y & 0xFFFF, col);
            var_17 += 1;
            var_19 += 1;
            var_18 += 1;
            var_16 += 1;
        } while (var_17 < 9);
        sprite_draw_tiled_strip_at(0x56U, 0xD0, 0x94, 0x8C, 0xFFFFU, col);
        solid_rect_begin(((((s32) ((((s32) (sp0 * setup_scene_state.fade) / 255) & 0xFF) * 0xC0) / 255) & 0xFF) << 0x18) | 0xFFFFFF, 0xFFFFU);
        solid_rect_draw_xywh(0x1EU, 0xAD, 0xA4, 1, 5);
        setup_draw_stage_legend();
        setup_draw_stage_minimap();
        render_set_vertex_depth(6);
        sprite_set_active_resource(0x64);
        texture_bind_with_offsets(sprite_resource_table[0x64].resource + 0xC, 1, 1);
        sprite_draw_id_at(1U, 0, 0x2E, 0xFFFFU, -1U);
        sprite_draw_id_at(2U, 0x1BC, 0x2E, 0xFFFFU, -1U);
        sprite_set_active_resource(0x65);
        texture_bind_with_offsets(sprite_resource_table[0x65].resource + 0xC, 1, 1);
        if (setup_scene_state.fade != 0) {
            var_16_2 = 0;
            col = ((((s32) (sp0 * setup_scene_state.fade) / 255) & 0xFF) << 0x18) | 0xFFFFFF;
            ui_counter_step_wrap_or_bounce(&setup_scene_state.offset);
            var_22 = 0x2C0000;
            var_16_2 = 0x2C0000;
            if (setup_scene_state.arrow != 0) {
                if (setup_scene_state.direction > 0) {
                    var_22 = 0;
                } else if (setup_scene_state.direction < 0) {
                    var_16_2 = 0;
                }
            }
            p = &setup_scene_state;
            sprite_draw_id_uv_offset_at(0xAU, var_22, (s16) (0xC - p->offset), 0x50, 0xFFFFU, col);
            sprite_draw_id_uv_offset_at(0xBU, var_16_2, (s16) (p->offset + 0x1BE), 0x50, 0xFFFFU, col);
        }
        render_set_vertex_depth(8);
        var_16_3 = ((s32) (sp0 * setup_scene_state.fade) / 255) & 0xFF;
        if (setup_scene_state.flagA != 0) {
            var_16_4 = (s32) (var_16_3 * setup_scene_state.fadeA) / 255;
            goto block_14;
        }
        if (setup_scene_state.flagB != 0) {
            var_16_4 = (s32) (var_16_3 * setup_scene_state.fadeB) / 255;
block_14:
            var_16_3 = var_16_4 & 0xFF;
        }
        if (var_16_3 != 0) {
            col = (var_16_3 << 0x18) | 0xFFFFFF;
            if (setup_scene_state.flagB != 0) {
                var_23 = (0xE - setup_stage_heading_length(setup_scene_state.idB)) * 0xC;
            } else {
                var_23 = (0xE - setup_stage_heading_length(setup_scene_state.id)) * 0xC;
            }
            temp_23 = var_23;
            center=(s32)(temp_23+((u32)(temp_23>>1)>>31))>>1;center+=28;
            setup_draw_help_rows(center, 0x98, 0xE, 0xE, 0, col, 0, 1);
            setup_draw_help_rows(0x1C, 0xB6, 0xE, 0xE, 0, col, 2, 0xFF);
        }
    }
}
