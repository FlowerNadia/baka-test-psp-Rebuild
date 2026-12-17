typedef struct {u8 p0[8];s16 alpha;u8 p1[0x22e];u16 first;u8 p2[0x3a];u16 second;u8 p3[0x1f];u8 active;u8 p4[0x22];s16 x,y;} State2;
extern State2 D_08B0FEF8;
typedef struct {u8 p[0x420];u8* image;} Assets2;
extern Assets2 sprite_resource_table;
extern u8 D_00FFFFFF;
void sprite_set_active_resource(s32);
void texture_bind_direct(void*,s32,s32);
void sprite_draw_id_at(s32,s16,s16,u16,u32);
void ui_draw_decimal_at(s32,u16,s16,s16,u32,s32,s32);

void battle_draw_damage_numbers(void) {
    s16 pos[2];
    s16 x, y;
    u32 color;
    if (D_08B0FEF8.active) {
        sprite_set_active_resource(0x42);
        texture_bind_direct(sprite_resource_table.image + 12, 0, 0);
        color = (D_08B0FEF8.alpha << 24) | (u32)&D_00FFFFFF;
        pos[0] = D_08B0FEF8.x;
        pos[1] = D_08B0FEF8.y;
        x = pos[0] - 14;
        y = pos[1] + 40;
        if (D_08B0FEF8.first != 65535) {
            sprite_draw_id_at(361, x, y, 65535, color);
            x += 20;
            ui_draw_decimal_at(15, D_08B0FEF8.first, x, y, color, 0, 5);
        }
        if (D_08B0FEF8.second != 65535) {
            sprite_draw_id_at(361, x, y, 65535, color);
            ui_draw_decimal_at(15, D_08B0FEF8.second, (s16)(x + 20), y, color, 0, 5);
        }
    }
}