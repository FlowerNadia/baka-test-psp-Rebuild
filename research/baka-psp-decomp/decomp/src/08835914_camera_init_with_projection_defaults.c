typedef struct {
    f32 v[3];
} V3;

typedef struct {
    V3 a, b;
    f32 c[6];
    f32 m[3][16];
    V3 d, e, f, g;
    void *vt;
} Camera;

extern char camera_vtable[];
extern void vfpu_matrix4_identity(f32 *);

static inline Camera *base_init(Camera *p) {
    p->vt = camera_vtable;
    return p;
}

Camera *camera_init_with_projection_defaults(Camera *p, s32 mode) {
    V3 v;
    V3 *b, *d, *e, *f, *u;
    p = base_init(p);
    {
        b = &p->b;
        {
            f32 *m0 = p->m[0], *m1 = p->m[1], *m2 = p->m[2];
            e = &p->e;
            d = &p->d;
            f = &p->f;
            u = &p->g;
            v.v[0] = 0.0f; v.v[1] = 0.0f; v.v[2] = 0.0f; p->a = v;
            v.v[0] = 0.0f; v.v[1] = 0.0f; v.v[2] = 0.0f; *b = v;
            v.v[0] = 0.0f; v.v[1] = 0.0f; v.v[2] = 0.0f; *d = v;
            v.v[0] = 0.0f; v.v[1] = 0.0f; v.v[2] = 0.0f; *e = v;
            v.v[0] = 0.0f; v.v[1] = 0.0f; v.v[2] = 0.0f; *f = v;
            v.v[0] = 0.0f; v.v[1] = 1.0f; v.v[2] = 0.0f; *u = v;
            vfpu_matrix4_identity(m0);
            vfpu_matrix4_identity(m1);
            vfpu_matrix4_identity(m2);
        }
    }
    if (mode == 0) {
        p->c[0] = 45.0f; p->c[1] = 1.7647059f; p->c[2] = 10.0f; p->c[3] = 10000.0f;
    } else if (mode == 1) {
        p->c[0] = 0.0f; p->c[1] = 136.0f; p->c[2] = 0.0f; p->c[3] = 240.0f; p->c[4] = 200.0f; p->c[5] = 600.0f;
    } else {
        p->c[0] = 0.0f; p->c[1] = 272.0f; p->c[2] = 0.0f; p->c[3] = 480.0f; p->c[4] = 200.0f; p->c[5] = -400.0f;
    }
    return p;
}