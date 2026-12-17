typedef struct {s16 adjustment; u16 pad; void(*fn)(void*);} Ventry;
typedef union {struct {f32 x, y, z;}; s32 i[3];} Vec;
typedef struct {s32 a, b, c, flags, col1, col2, col3; Vec v1, v2; Ventry *vt;} Obj;
extern char gu_light_vtable[], D_00404040[], D_00FFFFFF[], D_00808080[];
static inline void initVec(Vec *p, f32 x, f32 y, f32 z) { Vec v; v.x = x; v.y = y; v.z = z; *p = v; }

Obj *gu_light_object_init(Obj *p, s32 a, s32 b, s32 c) {
    Vec v1, v2;
    p->vt = (Ventry *)gu_light_vtable;
    Vec *q1 = &p->v1;
    p->a = a;
    Vec *q2 = &p->v2;
    p->b = b;
    p->c = c;
    p->flags = 0;
    p->col1 = (s32)D_00404040;
    p->col2 = (s32)D_00FFFFFF;
    p->col3 = (s32)D_00808080;
    initVec(&v1, 0.f, 0.f, 0.f);
    initVec(&v2, 0.f, 0.f, 0.f);
    s32 x = v1.i[0], y = v1.i[1], z = v1.i[2];
    q1->i[0] = x;
    q1->i[1] = y;
    q1->i[2] = z;
    *q2 = v2;
    return p;
}