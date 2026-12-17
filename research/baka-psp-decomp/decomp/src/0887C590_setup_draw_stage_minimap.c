/* m2c draft; pspsnc-1.2.7503 -O2 -G0. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void sprite_set_active_resource(s32);            /* extern */
M2C_UNK sprite_draw_id_at(s32, s16, s16, M2C_UNK, s32); /* extern */
M2C_UNK texture_bind_with_offsets(s32, M2C_UNK, M2C_UNK);       /* extern */
extern M2C_UNK sprite_resource_table;
extern M2C_UNK setup_scene_state;
extern M2C_UNK D_FFFFFF;

void setup_draw_stage_minimap(void) {
    u8 sp0;
    u8 sp1;
    u8 *var_16;
    s16 temp_4_2;
    s16 temp_5;
    s32 temp_4;
    s32 temp_6; s32 centerx,centery,basex,basey;
    s32 var_17;
    s32 var_20;
    s32 var_20_2;
    s32 temp_16;
    s32 temp_18;
    u8 var_6;

    var_20 = ((s32) (M2C_FIELD(&setup_scene_state, s16 *, 0x10) * M2C_FIELD(&setup_scene_state, u16 *, 0xC6)) / 255) & 0xFF;
    if (M2C_FIELD(&setup_scene_state, u8 *, 0x92) != 0) {
        var_20_2 = (s32) (var_20 * M2C_FIELD(&setup_scene_state, u16 *, 0xAC)) / 255;
        goto block_4;
    }
    if (M2C_FIELD(&setup_scene_state, u8 *, 0x93) != 0) {
        var_20_2 = (s32) (var_20 * M2C_FIELD(&setup_scene_state, u16 *, 0xAE)) / 255;
block_4:
        var_20 = var_20_2 & 0xFF;
    }
    if (var_20 != 0) {
        var_20 = (var_20 << 0x18) | (s32)&D_FFFFFF;
        temp_18 = M2C_FIELD(&setup_scene_state,u8*,0xCC);
        sp1 = M2C_FIELD(&setup_scene_state, u8 *, 0xCE);
        temp_16 = M2C_FIELD(&setup_scene_state, u8 *, 0xCD);
        sp0 = M2C_FIELD(&setup_scene_state, u8 *, 0xCF);
        sprite_set_active_resource(0x65);
        texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0x650) + 0xC, 1, 1);
        var_17 = 0;
        if (var_17 < M2C_FIELD(&setup_scene_state, u8 *, 0xD1)) {
            basex=temp_18*4; basey=temp_16*4;
            temp_4 = (sp1 - temp_18) * 4;
            centerx=(s32)((((u32)((168-temp_4)>>1))>>31)-temp_4+168)>>1; temp_6 = (sp0-temp_16)*4; centery=(s32)((((u32)((124-temp_6)>>1))>>31)-temp_6+124)>>1;

            temp_18 = 0xFFFF;
            var_16 = (u8*)&setup_scene_state;
            do {
                temp_4_2=M2C_FIELD(var_16,u8*,0xE1)*4+202; temp_5=M2C_FIELD(var_16,u8*,0xE2)*4+136;
                temp_4_2-=basex; temp_5-=basey;
                temp_4_2+=centerx-2; temp_5+=centery-2;

                var_6 = M2C_FIELD(var_16, u8 *, 0xD8);
                if ((s32) var_6 >= 0xA) {
                    sprite_draw_id_at(0x5E, temp_4_2, temp_5, temp_18, var_20);
                } else {
                    if ((s32) var_6 >= 5) {
                        var_6 = var_6 - 3;
                    } else if ((s32) var_6 > 0) {
                        var_6 = 1;
                    }
                    sprite_draw_id_at((var_6 + 0x5F) & 0xFFFF, temp_4_2, temp_5, temp_18, var_20);
                }
                var_17 += 1;
                var_16 += 0x14;
            } while (var_17 < (s32) M2C_FIELD(&setup_scene_state, u8 *, 0xD1));
        }
    }
}
