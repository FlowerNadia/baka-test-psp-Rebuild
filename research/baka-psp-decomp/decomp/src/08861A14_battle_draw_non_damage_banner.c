typedef struct EffectPos { s16 x, y; } EffectPos;
typedef struct EffectState {
    u8 pad0[8];
    s16 alpha;
    u8 padA[650];
    u8 overlay, pad295[3];
    u8 fixed, pad299[3];
    s16 timer, fade;
    u8 pad2a0[8];
    f32 scale, scale2;
    u8 pad2b0[2], state, pad2b3[5];
    EffectPos pos;
} EffectState;
typedef struct EffectResources { u8 pad[1056]; u8 *resource; } EffectResources;
extern EffectState D_08B0FEF8;
extern EffectResources sprite_resource_table;
extern char D_00FFFFFF[];
extern void sprite_set_active_resource(s32), texture_bind_direct(void *, s32, s32);
extern void sprite_draw_id_at(s32, s32, s32, u32, u32), sprite_draw_centered_scale(s32, s32, s32, u32, u32, f32);
extern f32 math_abs_f32(f32);

static inline void draw_dynamic(s32 id, s32 alpha, s32 x, s32 y) {
    u32 opacity = alpha * 255;
    u32 col;
    alpha = 255;
    x &= 0xFFFF;
    y &= 0xFFFF;
    col = ((opacity / (u32)alpha) << 24) | (u32)D_00FFFFFF;
    sprite_draw_centered_scale(id, x, y, 0xFFFF, col, D_08B0FEF8.scale);
    if (D_08B0FEF8.overlay) {
        f32 scale = D_08B0FEF8.scale2;
        u32 amount = (u32)(math_abs_f32(scale - 3.0f) * 255.0f * 0.5f);
        u32 col2 = (((D_08B0FEF8.alpha * amount) / (u32)alpha) << 24) | (u32)D_00FFFFFF;
        sprite_draw_centered_scale(id, x, y, 0xFFFF, col2, scale);
    }
}

void battle_draw_non_damage_banner(void) {
    EffectPos p = D_08B0FEF8.pos;
    s32 next = D_08B0FEF8.timer - 1;
    s32 state;
    D_08B0FEF8.timer = next;
    if ((s16)next <= 0) goto expired;
    sprite_set_active_resource(66);
    texture_bind_direct(sprite_resource_table.resource + 12, 0, 0);
    state = D_08B0FEF8.state;
    if (state == 2) goto draw2;
    goto draw3;
expired:
    D_08B0FEF8.timer = 0;
    return;

draw2:
    if (D_08B0FEF8.fixed) {
        s32 alpha = D_08B0FEF8.alpha;
        s32 y = p.y + 40;
        u32 col = ((alpha * D_08B0FEF8.fade / 255) << 24) | (u32)D_00FFFFFF;
        sprite_draw_id_at(366, p.x, (s16)y, 0xFFFF, col);
    } else {
        s32 alpha = D_08B0FEF8.alpha;
        s32 y = p.y + 40;
        u32 opacity = alpha * 255;
        s32 dx = p.x & 0xFFFF;
        u32 col;
        y &= 0xFFFF;
        col = ((opacity / 255U) << 24) | (u32)D_00FFFFFF;
        sprite_draw_centered_scale(366, dx, y, 0xFFFF, col, D_08B0FEF8.scale);
        if (D_08B0FEF8.overlay) {
            f32 scale = D_08B0FEF8.scale2;
            u32 amount = (u32)(math_abs_f32(scale - 3.0f) * 255.0f * 0.5f);
            u32 col2 = (((D_08B0FEF8.alpha * amount) / 255U) << 24) | (u32)D_00FFFFFF;
            sprite_draw_centered_scale(366, dx, y, 0xFFFF, col2, scale);
        }
    }
    goto done;
draw3:
    if (state != 3) goto done;
    if (D_08B0FEF8.fixed) {
        s32 alpha = D_08B0FEF8.alpha;
        s32 y = p.y + 40;
        u32 col = ((alpha * D_08B0FEF8.fade / 255) << 24) | (u32)D_00FFFFFF;
        sprite_draw_id_at(367, p.x, (s16)y, 0xFFFF, col);
    } else {
        s32 alpha = D_08B0FEF8.alpha;
        s32 x = p.x;
        s32 y = p.y + 40;
        draw_dynamic(367, alpha, x, y);
    }
    goto done;
done:
    return;
}
