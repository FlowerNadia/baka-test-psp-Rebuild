extern f32 D_08956D1C;

typedef struct {
    u8 pad[0x5C];
    u32 color;
} Obj;

f32 gmo_material_get_alpha_86(Obj *p) {
    if (!p) {
        return 0.0f;
    }
    return (f32)((p->color >> 24) & 0xFF) * D_08956D1C;
}
