typedef struct { f32 x, y, z, w; } V4;
typedef struct { f32 f[16]; } M4;
typedef struct {
    u16 u, v;
    u32 color;
    u8 pad[0x18];
} Vertex32;
typedef struct {
    s32 tick;
    s32 unk4;
    f32 x, y, z;
    u8 pad14[0x18];
    f32 scale;
    u8 pad30[8];
    Vertex32 verts[4];
} Obj8;

extern void gum_push_matrix(void);
extern void gum_pop_matrix(void);
extern void vfpu_matrix4_identity(M4 *);
extern M4 *vfpu_matrix4_multiply(M4 *, void *, M4 *);
extern void sceGumMultMatrix(M4 *);
extern void scale_current_matrix_3x3(V4 *);
extern void sceKernelDcacheWritebackRange(void *, s32);
extern void gum_draw_array(s32, s32, s32, s32, void *);
extern u8 D_FFFFFF;

static inline void set_vec3(V4 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void particle_draw_quad(Obj8 *obj, u16 *uv, u32 color, void *parent) {
    M4 baseMat;
    V4 scale;
    M4 m;
    M4 copied;
    M4 returned[2];
    f32 s = obj->scale;
    V4 *sptr;
    u16 *uvp;
    u32 alpha;
    s32 uv_idx;
    s32 i;
    u32 packed;

    set_vec3(&scale, s, s, s);
    sptr = &scale;
    uvp = uv;
    alpha = color;
    if (obj->tick < 10) {
        alpha = (color >> 24) * obj->tick / 10U;
    }

    gum_push_matrix();
    {
        f32 ox = obj->x;
        f32 oy = obj->y;
        f32 oz = obj->z;
        vfpu_matrix4_identity(&baseMat);
        baseMat.f[12] = ox;
        baseMat.f[13] = oy;
        baseMat.f[14] = oz;
    }
    vfpu_matrix4_multiply(&returned[0], parent, &baseMat);
    copied.f[0] = returned[0].f[0];
    copied.f[1] = returned[0].f[1];
    copied.f[2] = returned[0].f[2];
    copied.f[3] = returned[0].f[3];
    copied.f[4] = returned[0].f[4];
    copied.f[5] = returned[0].f[5];
    copied.f[6] = returned[0].f[6];
    copied.f[7] = returned[0].f[7];
    copied.f[8] = returned[0].f[8];
    copied.f[9] = returned[0].f[9];
    copied.f[10] = returned[0].f[10];
    copied.f[11] = returned[0].f[11];
    copied.f[12] = returned[0].f[12];
    copied.f[13] = returned[0].f[13];
    copied.f[14] = returned[0].f[14];
    copied.f[15] = returned[0].f[15];
    m = copied;
    baseMat = m;
    sceGumMultMatrix(&baseMat);
    scale_current_matrix_3x3(sptr);

    uv_idx = 0;
    i = 0;
    packed = (alpha << 24) | (color & (u32)&D_FFFFFF);
    color = (u32)obj;
    do {
        if (uvp != 0) {
            ((Obj8 *)color)->verts[0].u = uvp[uv_idx++];
            ((Obj8 *)color)->verts[0].v = uvp[uv_idx++];
        } else {
            ((Obj8 *)color)->verts[0].u = 0;
            ((Obj8 *)color)->verts[0].v = 0;
        }
        ((Obj8 *)color)->verts[0].color = packed;
        i++;
        color += 0x20;
    } while (i < 4);

    sceKernelDcacheWritebackRange(obj->verts, 0x80);
    gum_draw_array(4, 0x1FE, 4, 0, obj->verts);
    gum_pop_matrix();
}
