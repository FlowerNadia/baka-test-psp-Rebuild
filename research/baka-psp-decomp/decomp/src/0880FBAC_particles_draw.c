typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 x, y, z, w;
} __attribute__((aligned(16))) Mat4;

typedef struct {
    s32 x;
    s32 y;
} Point;

typedef struct {
    u8 phase;
    s8 direction;
    u8 pad2[2];
    f32 angle;
    f32 radius;
    f32 velocity;
    f32 scale;
    u8 pad14[12];
    Vec4 pos;
    s32 x;
    s32 y;
    u8 pad38;
    s8 anim;
    u8 pad3A[6];
} Particle;

typedef struct {
    u8 count;
    u8 speed;
    u16 finished;
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    u32 dimensions;
    u32 tex_count;
    u8 pad1C[4];
    Particle particles[96];
    u16 unk1820;
    u16 alpha;
} ParticleSys;

typedef struct {
    u32 uv;
    u32 color;
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Vertex;

extern ParticleSys D_089693C0;
extern void *D_0893C00C[];

extern void vec4_set_point(Vec4 *, f32, f32, f32);
extern void particle_init(Particle *, u16, u16, u8, s8);
extern void render_draw_2d_triangle_strip(Vertex *, s32);
extern void *vec4_copy(Vec4 *, const Vec4 *);
extern void *vfpu_matrix4_identity(Mat4 *);
extern void *vfpu_matrix4_transform_vec4(Vec4 *, const Mat4 *, const Vec4 *);
extern void *vfpu_matrix4_add_translation_xyz(Mat4 *, const Mat4 *, const Vec4 *);
extern void *vfpu_matrix4_rotate_y(Mat4 *, const Mat4 *, f32);
extern void *vfpu_matrix4_rotate_x(Mat4 *, const Mat4 *, f32);

#define DEG2RAD(a) (((a) < 180.0f ? ((a) / 180.0f) : (((a) - 360.0f) / 180.0f)) * 3.1415927f)

static inline void set_vert(Vertex *v, u16 x, u16 y, u32 z, u32 uv, u32 col) {
    v->uv = uv;
    v->color = col;
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void set_point(Point *t, s32 x, s32 y) {
    t->x = x;
    t->y = y;
}

u16 particles_draw(u8 arg0, u8 arg1, u8 arg2, u16 arg3) {
    u32 uv[4];
    Point pts[4];
    Point tex;
    Vec4 pos;
    Vec4 offset;
    Mat4 mat;
    Vertex verts[4];
    u16 alpha;
    u16 half_w;
    u16 half_h;
    u16 finished_cnt;
    Particle *p = D_089693C0.particles;
    s32 i;
    s32 j;

    if (D_089693C0.count == 0 || D_089693C0.finished != 0 || arg3 == 0) {
        return 1;
    }

    alpha = (D_089693C0.alpha * arg3) / 255;
    half_w = D_089693C0.w / 2;
    half_h = D_089693C0.h / 2;
    finished_cnt = 0;

    for (i = 0; i < D_089693C0.count; i++) {
        if (arg2 == 1) {
            p->phase++;
            if ((p->angle += 1.0f) >= 360.0f) {
                p->angle -= 360.0f;
            }
            p->pos.y += p->velocity;
        }

        set_point(&tex, p->x + D_089693C0.particles[i].anim * D_089693C0.w, p->y);
        uv[0] = tex.x | (tex.y << 16);
        uv[1] = tex.x | ((tex.y + D_089693C0.h) << 16);
        uv[2] = (tex.x + D_089693C0.w) | (tex.y << 16);
        uv[3] = (tex.x + D_089693C0.w) | ((tex.y + D_089693C0.h) << 16);

        if ((p->direction > 0 && p->pos.y > (f32)D_089693C0.h + 272.0f) ||
            (p->direction <= 0 && p->pos.y < -(f32)D_089693C0.h)) {
            if (arg0 == 0) {
                particle_init(p, i, D_089693C0.h, 0, p->direction);
            } else {
                finished_cnt++;
                if (finished_cnt >= D_089693C0.count) {
                    D_089693C0.finished = 1;
                    return 1;
                }
                if (p->direction > 0) {
                    p->pos.y = (f32)D_089693C0.h + 304.0f;
                } else {
                    p->pos.y = -(f32)D_089693C0.h;
                }
                p++;
                continue;
            }
        }

        vec4_copy(&pos, &p->pos);
        pos.x += p->radius * ((f32 (*)(u8))D_0893C00C[4])(p->phase);
        vfpu_matrix4_identity(&mat);
        if (arg1 != 0) {
            vfpu_matrix4_rotate_x(&mat, &mat, DEG2RAD(p->angle));
            vfpu_matrix4_rotate_y(&mat, &mat, DEG2RAD(p->angle));
        }
        vfpu_matrix4_add_translation_xyz(&mat, &mat, &pos);

        for (j = 0; j < 4; j++) {
            vec4_set_point(&offset, 0.0f, 0.0f, 0.0f);
            offset.x += (j < 2) ? -((f32)half_w * p->scale) : ((f32)half_w * p->scale);
            offset.y += ((j % 2) != 0) ? ((f32)half_h * p->scale) : -((f32)half_h * p->scale);
            vfpu_matrix4_transform_vec4(&pos, &mat, &offset);
            pts[j].x = (u16)(s32)pos.x;
            pts[j].y = (u16)(s32)pos.y;
        }

        p++;
        pos.z = 65535.0f;

        set_vert(&verts[0], (u16)pts[0].x, (u16)pts[0].y, (u32)pos.z, uv[0],
            (D_089693C0.unk1820 != 0) ? ((alpha << 24) | (alpha << 16) | (alpha << 8) | alpha) : ((alpha << 24) | 0x00FFFFFF));
        set_vert(&verts[1], (u16)pts[1].x, (u16)pts[1].y, (u32)pos.z, uv[1], verts[0].color);
        set_vert(&verts[2], (u16)pts[2].x, (u16)pts[2].y, (u32)pos.z, uv[2], verts[0].color);
        set_vert(&verts[3], (u16)pts[3].x, (u16)pts[3].y, (u32)pos.z, uv[3], verts[0].color);

        render_draw_2d_triangle_strip(verts, 4);
    }

    return 0;
}
