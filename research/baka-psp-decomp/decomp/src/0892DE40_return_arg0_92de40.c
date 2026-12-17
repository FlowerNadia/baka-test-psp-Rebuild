/* identical to return_arg0_92c8a0 (matched), with its names changed by decompdecomp */
typedef struct { float x,y,z; } Vec3Local;
s32 return_arg0_92de40(s32 a) { return a; }
Vec3Local *vec3_init_xyz(Vec3Local *a, float x,float y,float z) { a->x=x;a->y=y;a->z=z;return a; }
void vec3_add_into(Vec3Local *a, Vec3Local *b, Vec3Local *c) { Vec3Local t; t.x=b->x+c->x;t.y=b->y+c->y;t.z=b->z+c->z;*a=t; }
extern u16 *jis_to_unicode_table;
u16 jis_to_unicode_or_default(s32 a,u16 b) { u16 t=jis_to_unicode_table[(u16)a]; return t ? t:b; }