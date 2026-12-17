typedef struct{u8 pad0[0x14];void(*seed)(u32);u32(*random)(u32);u8 pad1c[0x50-0x1c];u32(*clock)(void);} SystemAPI;
extern SystemAPI D_0893C00C;
typedef struct{u8 pad0[0x14];f32 x,y,z;u8 pad20[0x10];s32 a,b;} Particle;
extern f32 math_cos_f32(f32),math_sin_f32(f32);
void particle_randomize_velocity(Particle*p){f32 angle[3];D_0893C00C.seed(D_0893C00C.clock());angle[0]=(f32)D_0893C00C.random(32767)*6.2831855f/32767.f;angle[1]=(f32)D_0893C00C.random(32767)*1.5707964f/32767.f;angle[2]=(f32)D_0893C00C.random(32767)*3.1415927f/32767.f;p->x=math_cos_f32(angle[0])*math_sin_f32(angle[1])*5.f;p->z=math_sin_f32(angle[0])*math_sin_f32(angle[1])*5.f;f32 y=math_cos_f32(angle[1])*angle[2];p->a=0;p->b=0;p->y=y*2.5f;}