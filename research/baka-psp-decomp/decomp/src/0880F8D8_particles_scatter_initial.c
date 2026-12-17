typedef struct {
    u8 data[64];
} Particle;

typedef struct {
    u8 count;
    u8 pad;
    u16 field;
    u8 pad2[60];
    Particle items[96];
} Particles;

typedef struct {
    void *pad[6];
    u32 (*random)(s32);
} RandomOps;

extern RandomOps D_0893C00C;
extern Particles D_089693C0;
extern void vec4_set_point(void *, f32, f32, f32);

void particles_scatter_initial(void) {
    s32 i;
    u16 offset;
    D_089693C0.field = 0;
    offset = 0;
    for (i = 0; i < D_089693C0.count; i++) {
        vec4_set_point(&D_089693C0.items[i], (f32)D_0893C00C.random(480), (f32)-offset, 0.0f);
        offset += D_0893C00C.random(100);
    }
}
