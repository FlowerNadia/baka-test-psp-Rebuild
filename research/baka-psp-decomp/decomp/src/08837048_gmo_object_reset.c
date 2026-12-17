extern void gmo_load_asset_step(void*,u8);
void gmo_object_load_step(void*p,u8 x){gmo_load_asset_step((char*)p+36,x&255);}
typedef struct {float x,y,z;} Vec;
typedef struct {Vec a,b,c;u32 d,color;float dt;u32 flags;} Obj;
extern void gmo_object_release(Obj*);
static inline void setvec(Vec*v,float x,float y,float z){((s32*)v)[0]=*(s32*)&x;((s32*)v)[1]=*(s32*)&y;((s32*)v)[2]=*(s32*)&z;}
void gmo_object_reset(Obj*p){setvec(&p->a,0.f,0.f,0.f);setvec(&p->b,0.f,0.f,0.f);setvec(&p->c,1.f,1.f,1.f);gmo_object_release(p);p->color=0xff000000;p->dt=0.016666f;p->flags=65535;}
extern void sceGuLightColor(s32,s32,s32);
extern void gu_enable_state(s32);
extern void gu_disable_state(s32);
extern void gu_set_light(s32,s32,s32,void*);
void gu_light_submit(s32*p){sceGuLightColor(p[0],1,p[4]);sceGuLightColor(p[0],2,p[5]);sceGuLightColor(p[0],4,p[6]);if(p[3]){gu_enable_state(p[0]+11);gu_enable_state(10);}else gu_disable_state(p[0]+11);gu_set_light(p[0],p[1],p[2],p+7);}
typedef struct {s16 off,pad;void(*fn)(void*);} Slot;
void gu_light_dispatch_apply(void*p){Slot*s=(Slot*)((char*)*(void**)((char*)p+52)+40);s->fn((char*)p+s->off);}
