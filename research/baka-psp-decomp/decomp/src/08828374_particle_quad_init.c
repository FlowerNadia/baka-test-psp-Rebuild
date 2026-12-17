extern s32 D_08963068;extern void *memset(void *,s32,s32);
typedef struct {float x,y,z;} V;
static inline V make(float x,float y,float z){V v;v.x=x;v.y=y;v.z=z;return v;}
static inline void set(V*p,float x,float y,float z){*p=make(x,y,z);}
void *particle_quad_init(void *a){
*(s32*)a=0;*(void**)((char*)a+4)=&D_08963068;
*(s32*)((char*)a+0x30)=0;*(s32*)((char*)a+0x34)=0;
memset((char*)a+0x38,0,128);
set((V*)((char*)a+0x40),0.f,0.f,1.f);
set((V*)((char*)a+0x60),0.f,0.f,1.f);
set((V*)((char*)a+0x80),0.f,0.f,1.f);
set((V*)((char*)a+0xa0),0.f,0.f,1.f);
set((V*)((char*)a+0x4c),-.5f,-.5f,0.f);
set((V*)((char*)a+0x6c),-.5f,.5f,0.f);
set((V*)((char*)a+0x8c),.5f,-.5f,0.f);
set((V*)((char*)a+0xac),.5f,.5f,0.f);return a;}