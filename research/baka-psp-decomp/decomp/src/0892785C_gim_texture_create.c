typedef struct {s32 a0,a4,a8,ac,a10,a14,a18;s16 a1c,a1e;s32 a20,a24;f32 a28,a2c,a30,a34,a38;s32 a3c,a40,a44,a48,a4c,a50,a54,a58,a5c,a60,a64,a68,a6c,a70,a74,a78,a7c,a80,a84,a88;} Obj;
extern Obj*gim_alloc_object(s32);extern void gim_texture_release(Obj*);extern s32 gim_texture_load_picture(Obj*,s32);
extern const f32 D_0895705C,D_08957060,D_08957064,D_08957068;
Obj*gim_texture_create(s32 a){Obj*p=gim_alloc_object(0x90);if(!p)return 0;
p->a0=1;p->a4=0;p->a8=0;p->ac=0;p->a10=0;p->a14=0;p->a18=0;p->a1c=0;p->a1e=0;p->a20=0;p->a24=0;
p->a28=D_0895705C;p->a2c=D_0895705C;p->a30=D_08957060;p->a34=D_08957064;p->a38=D_08957068;
p->a3c=0;p->a40=0;p->a44=0;p->a48=0;p->a4c=0;p->a50=0;p->a54=0;p->a58=0;p->a5c=-1;p->a60=0;p->a64=0;p->a68=255;p->a6c=0;p->a70=1;p->a74=0;p->a78=1;p->a7c=1;p->a80=7;p->a84=0;p->a88=0;
if(__builtin_expect(a!=0,1)&&!gim_texture_load_picture(p,a)){gim_texture_release(p);return 0;}return p;}