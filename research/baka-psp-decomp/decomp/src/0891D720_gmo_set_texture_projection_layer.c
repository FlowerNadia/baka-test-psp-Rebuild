typedef struct {u8 pad[0x14];u32 flags;u8 pad2[0x98];s32 values[4];s32 other[4];} State;
extern State gmo_command_context;
void gmo_set_texture_projection_layer(s32 i,s32 a,s32 b){
    State *p = &gmo_command_context;
    union { u64 wide; struct { u32 val; s32 *q; } s; } u;
    union { u64 wide; struct { s32 *p; s32 t; } s; } vp;
    u.s.q = p->other + i;
    vp.s.p = p->values + i;
    u.s.val = vp.s.p[3];
    if ((vp.s.t = a, (s32)u.s.val != vp.s.t) || (u.s.val = u.s.q[1], vp.s.t = b, (s32)u.s.val != vp.s.t)) {
        vp.s.p[3] = a;
        u.s.val = p->flags;
        u.s.q[1] = b;
        u.s.val |= 0x1200;
        u.s.q = (s32 *)p->values[3];
        p->flags = u.s.val;
        if (u.s.q || p->other[1]) p->other[3] = 0;
        else if (p->other[0] || p->other[2]) p->other[3] = 1;
        else p->other[3] = -1;
    }
}