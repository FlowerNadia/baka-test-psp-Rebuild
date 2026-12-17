typedef struct {char pad[0x20];s32 *c;char pad24[0x10];s32 nc;} Obj;
s32 gmo_get_material(Obj*p,s32 i){s32 r;i&=0xfff;r=0;if(p){s32 v=0;if(i<p->nc)v=p->c[i];r=v;}return r;}