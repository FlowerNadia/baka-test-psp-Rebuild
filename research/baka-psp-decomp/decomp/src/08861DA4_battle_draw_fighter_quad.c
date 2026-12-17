extern u8 D_00FFFFFF[];
typedef struct{u8 pad0[6];s16 offset;u8 pad8[12];u16 image;u8 pad16[2];f32 angle,scale;u8 pad20[4];s16 x,y;} AnimObj;
typedef struct{u8 p0[5];u8 selected;u8 p6[2];s16 alpha;u8 pA[8];s16 x,y;u8 p16[0x27C];s16 phase;} AnimState;
typedef struct{u32 uv,color;f32 x,y;} QuadVertex;
extern AnimState D_08B0FEF8;
extern f32 (*D_0893C00C[])(u8);
extern f32 D_0893EC80[];
u8 battle_opposite_side(u8);u32 sprite_get_packed_uv(u16);
void memset(void*,s32,s32);
void quad_draw_z_rotated_scaled(QuadVertex*,void*,f32*,s32,f32,f32);

void battle_draw_fighter_quad(AnimObj*obj,u8 side,u8 flip){
    void *resource;
    s32 yoff;
    u8 f = flip;
    s16 dx, dy;
    s16 shiftx, shifty;
    s32 color;
    u8 selected;
    u32 u, vv, v00, v01, v10, v11;
    f32 phase, wave, angle, scale;
    if (!(obj->scale <= 0.0f)) {
        color = (D_08B0FEF8.alpha << 24) | (u32)D_00FFFFFF;
        dx = (s16)((obj->scale - 1.0f) * 168.0f * 0.5f);
        yoff = (s16)((1.0f - obj->scale) * 168.0f * 0.5f);
        shiftx = 0;
        shifty = 0;
        selected = battle_opposite_side(side);
        resource = D_0893EC80;
        if (selected == D_08B0FEF8.selected) {
            phase = D_08B0FEF8.phase * 0.0078125f;
            wave = D_0893C00C[3]((u8)D_08B0FEF8.phase);
            if (selected == 1) shiftx = (s16)-(s32)(phase * 40.0f);
            else shiftx = (s16)(s32)(phase * 40.0f);
            shifty = (s16)(s32)(wave * -30.0f);
        }
        if (side == 1) dx = -dx;
        dy = (s16)(yoff - obj->offset);
        f32 pos[4] = {(f32)(obj->x + 84) + (f32)dx + (f32)shiftx + (f32)D_08B0FEF8.y + (f32)D_08B0FEF8.x, (f32)(obj->y + 84) + (f32)dy + (f32)shifty, 0, 0};
        QuadVertex v[4];
        u = sprite_get_packed_uv(obj->image) & 0xFFFF;
        vv = (sprite_get_packed_uv(obj->image) & 0xFFFF0000) >> 16;
        memset(v, 0, 64);
        v[3].color = color; v[2].color = color; v[1].color = color; v[0].color = color;
        v00 = u | (vv << 16);
        v01 = u | ((vv + 168) << 16);
        v10 = (u + 168) | (vv << 16);
        v11 = (u + 168) | ((vv + 168) << 16);
        scale = obj->scale;
        angle = obj->angle * 3.1415927f;
        if (f == 0) {
            v[0].uv = v00; v[1].uv = v01; v[2].uv = v10; v[3].uv = v11;
            quad_draw_z_rotated_scaled(v, resource, pos, 0, angle / 180.0f, scale);
        } else {
            v[2].uv = v00; v[3].uv = v01; v[0].uv = v10; v[1].uv = v11;
            quad_draw_z_rotated_scaled(v, resource, pos, 0, angle / -180.0f, scale);
        }
    }
}
