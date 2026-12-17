extern void gmo_object_set_owner(void*);
void gmo_material_set_owner(void*a){if(a)gmo_object_set_owner(a);}
typedef struct {u8 pad[0x18];u32 flags;s32 a[8];s32 n;} O;
s32 gmo_material_get_layer(O*p,s32 i){s32 r;i&=0xfff;r=0;if(p){s32 v=0;if(i<p->n)v=p->a[i];r=v;}return r;}
s32 gmo_material_get_pass_count(O*p){s32 r=1;if(p){s32 n=p->n;s32 f=p->flags;if(f&0xff0000){n+=(s32)__builtin_allegrex_ext(f,16,1);n+=(s32)__builtin_allegrex_ext(f,18,1);n+=(s32)__builtin_allegrex_ext(f,20,1);};r=n;}return r;}
extern f32 D_08956D08;
extern void gmo_unpack_rgba8(void*,s32*);
extern void gmo_material_apply_channel(void*,s32,s32,void*,s32,f32);
void gmo_material_set_color_82(void*a,s32 b){s32 v[4];if(a){gmo_unpack_rgba8(v,&b);gmo_material_apply_channel(a,0x82,0,v,4,D_08956D08);}}