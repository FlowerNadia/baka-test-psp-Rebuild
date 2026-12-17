typedef struct { char pad0[0x14]; u32 flags; char pad18[0x10]; s32 *items; char pad2c[0x10]; volatile s32 count; volatile s32 current; volatile f32 value; char pad48[0x14]; s32 sel; } Obj3;
extern void gmo_motion_set_time(s32, f32);
void gmo_select_motion(Obj3 *p, s32 i, f32 f) {
    if (p) {
        s32 n = i & 0xfff;
        s32 count = p->count;
        s32 offset = n * 4;
        p->value = f;
        p->current = i;
        if (n < count) {
            n = *(s32 *)(offset + (u32)p->items);
        } else {
            n = 0;
        }
        gmo_motion_set_time(n, 0.0f);
    }
}