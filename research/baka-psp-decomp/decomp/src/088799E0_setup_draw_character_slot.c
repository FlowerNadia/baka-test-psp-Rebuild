typedef struct {
    s16 x;
    u8 pad[10];
} SlotPos;

typedef struct {
    u8 pad[0x54];
    SlotPos slots[4];
} PosTable;

extern PosTable setup_scene_state;
extern u8 system_save_live[];
extern u8 D_00FFFFFF[];
extern u8 D_00220088[];

typedef struct {
    u8 *tex;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} TexEntry;

extern TexEntry sprite_resource_table[];

extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void *, s32, s32);
extern void sprite_draw_horizontal_strip_at(u16, u16, u16, s32, s32, s32);
extern s32 character_unlock_requirements_met(s32, void *);
extern void sprite_draw_tile_at(s32, s32, s16, s16, s32, s32);
extern void sprite_draw_id_at(u16, s16, s16, s32, s32);
extern void sprite_draw_x_advance_at(u16, s32, s16, s16, s32, s32);

void setup_draw_character_slot(u8 a0, u8 a1, u8 a2, u8 a3) {
    s16 x, y;
    s32 color;
    if (a0 < 4 && a1 < 3 && a3 != 0) {
        x = setup_scene_state.slots[a0].x + 0x112;
        y = a0 * 0x36 + 0x2C;
        color = ((s32)a3 << 24) | (s32)D_00FFFFFF;
        if (x < 0x1E0) {
            s32 id;
            s16 y2;
            sprite_set_active_resource(0x65);
            texture_bind_with_offsets(sprite_resource_table[0x65].tex + 12, 1, 1);
            id = 0x4D;
            if (a1 != 0) {
                id = (a1 == 1) ? 0x50 : 0x53;
            }
            sprite_draw_horizontal_strip_at(id, x, y, 0xB4, 0xFFFF, color);
            id = 0x44;
            if (a1 != 0) {
                id = (a1 == 1) ? 0x47 : 0x4A;
            }
            sprite_draw_horizontal_strip_at(id, x, y, 0xB4, 0xFFFF, color);
            if (a2 < 9) {
                s32 tex_id = 0x67;
                if (character_unlock_requirements_met(a2, system_save_live + 0x15D8) != 0) {
                    tex_id = 0x66;
                }
                sprite_set_active_resource(tex_id);
                texture_bind_with_offsets(*(u8 **)(tex_id * 16 + (u32)sprite_resource_table) + 12, 0, 0);
                sprite_draw_tile_at(0x91, (a2 >> 1) * 0x2C0000 + ((a2 & 1) ? 0x80 : 0), x + 0x3A, y + 2, 0xFFFF, color);
            }
            sprite_set_active_resource(0x65);
            texture_bind_with_offsets(sprite_resource_table[0x65].tex + 12, 0, 0);
            id = 0x24;
            if (a1 != 0) {
                id = (a1 == 1) ? 0x27 : 0x2A;
            }
            sprite_draw_id_at(id, (s16)(x + 2), y2 = (s16)(y + 0x14), 0xFFFF, color);
            sprite_draw_x_advance_at(id + 1, 0x36, x + 6, y2, 0xFFFF, color);
            sprite_draw_id_at(id + 2, x + 0x3C, y2, 0xFFFF, color);
            if (a2 < 9 && character_unlock_requirements_met(a2, system_save_live + 0x15D8) != 0) {
                sprite_draw_tile_at(0x23, a2 * 0x120000 + (s32)D_00220088, x + 6, y + 0x18, 0xFFFF, color);
            }
            if (a0 == 0) {
                sprite_draw_id_at(0x31, x + 6, y + 6, 0xFFFF, color);
            } else {
                s16 icon = a0 + 0x2D;
                sprite_draw_id_at(0x2D, x + 6, y + 6, 0xFFFF, color);
                sprite_draw_id_at(icon, x + 0x24, y + 6, 0xFFFF, color);
            }
        }
    }
}