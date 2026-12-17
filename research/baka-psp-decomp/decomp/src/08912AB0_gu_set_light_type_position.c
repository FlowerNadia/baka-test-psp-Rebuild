typedef struct {u32 a,b;u32 *list;} GuState;
typedef struct { float x, y, z; } FVec3;
#define sendCommandi(g, cmd, arg) (*((g)->list++) = ((cmd) << 24) | arg)
static inline void sendCommandf(GuState *g, int cmd, float argument) {
    union { float f; unsigned int i; } t;
    t.f = argument;
    sendCommandi(g, cmd, (t.i >> 8));
}
static inline __attribute__((always_inline)) void gu_light(GuState *g, int light, int type, int components, const FVec3 *position)
{
    int kind = 2;
    if (components != 8)
        kind = components == 6;
    sendCommandf(g, 99 + light * 3, position->x);
    sendCommandf(g, 100 + light * 3, position->y);
    sendCommandf(g, 101 + light * 3, position->z);
    sendCommandi(g, 95 + light, (type << 8) | kind);
}
void gu_set_light_type_position(GuState *g, int light, int type, int components, const FVec3 *position)
{
    gu_light(g, light, type, components, position);
}
