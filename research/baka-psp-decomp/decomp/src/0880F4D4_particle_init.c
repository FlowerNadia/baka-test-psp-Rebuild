typedef struct {u8 id;s8 direction;u8 pad2[2];f32 angle,radius,velocity,scale;u8 pad14[12];f32 pos[4];s32 x,y;} Particle;
typedef struct {u8 pad0;u8 speed;u8 pad2[10];s32 x,y;u32 dimensions,count;} ParticleConfig;
extern u32 (*D_0893C00C[])(u32);extern ParticleConfig D_089693C0;
extern void vec4_set_point(void*,f32,f32,f32);
void particle_init(Particle *p,u16 id,u16 margin,u8 init,s8 dir){
union {u64 wide;struct{u32 (*first)(u32);ParticleConfig *cfg;}v;} locals;locals.v.first=D_0893C00C[6];locals.v.cfg=&D_089693C0;f32 zero=0.0f;f32 *pos=p->pos;u8 frame;f32 scale;u32 radius;
if(init){p->id=locals.v.first(256);p->angle=(f32)D_0893C00C[6](360);locals.v.first=D_0893C00C[6];}
p->scale=1.0f-(f32)locals.v.first(50)*0.01f;
radius=D_0893C00C[6](30);scale=p->scale;p->radius=(f32)radius+30.0f;
frame=0;if(locals.v.cfg->count>=2)frame=id%locals.v.cfg->count;
p->x=locals.v.cfg->x+(locals.v.cfg->dimensions&65535)*frame;
p->y=locals.v.cfg->y+((locals.v.cfg->dimensions&0xffff0000)>>16)*frame;
if(dir>0){p->direction=1;p->velocity=(f32)locals.v.cfg->speed*scale;vec4_set_point(pos,(f32)D_0893C00C[6](480),(f32)-(s32)margin,zero);}
else{p->direction=-1;p->velocity=-((f32)locals.v.cfg->speed*(2.0f-scale));vec4_set_point(pos,(f32)D_0893C00C[6](480),(f32)(margin+272),zero);}
}