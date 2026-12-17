typedef struct Vec4 { f32 x,y,z,w; } Vec4;
typedef struct AnimObj { char pad0[24]; union {u32 raw; struct {u32 low:2; u32 mode:3; u32 gap:3; u32 kind:2; u32 hi:22;} bits;} flags; char pad1c[4]; Vec4 *target; char pad24[28]; s32 frame; char attr44[12]; u32 dirty; f32 weights[5]; char pad68[24]; Vec4 attr80,attr90,attra0,attrb0; } AnimObj;
extern void gmo_bone_store_morph_weights(AnimObj *,s32,s32);
extern void gmo_quat_from_euler_zyx(Vec4 *,Vec4 *);
extern void gmo_quat_from_euler_yxz(Vec4 *,Vec4 *);
extern void quat_slerp(Vec4 *,Vec4 *,Vec4 *,f32);
extern void gmo_lerp_float_array(Vec4 *,Vec4 *,Vec4 *,s32,f32);
extern const f32 D_08956938;
void gmo_bone_apply_channel(AnimObj *p,s32 code,s32 unused,Vec4 *v,s32 extra,f32 delta) {
Vec4 tmp; Vec4 *dst; u32 mask; s32 index; u32 flags;f32 weight;struct WeightRec{u32 tag;f32 value;} *slot;
if(!p) return;
switch(code) {
case 0x42: { u32 f; p->frame=(s32)(0.5f+v->x); f=p->flags.raw; p->dirty|=0x08000800; p->flags.raw=f|0x800; } return;
case 0x43: {u32 flags=p->flags.raw;flags=__builtin_allegrex_ins(flags,0,8,2);p->flags.raw=flags;} mask=0x100; index=4; gmo_bone_store_morph_weights(p,0,extra); dst=p->target; break;
case 0x47: dst=&p->attrb0; mask=0x40; index=0; break;
case 0x48: dst=&p->attr80; mask=1; index=1; break;
case 0x49: dst=&p->attr90; mask=2; index=2; gmo_quat_from_euler_zyx(&tmp,v); v=&tmp; break;
case 0x4a: dst=&p->attr90; mask=2; index=2; gmo_quat_from_euler_yxz(&tmp,v); v=&tmp; break;
case 0x4b: dst=&p->attr90; mask=2; index=2; break;
case 0x4c: flags=p->flags.raw; dst=&p->attra0; mask=4; clear_mode: flags=__builtin_allegrex_ins(flags,0,2,3);index=3;p->flags.raw=flags; break;
case 0x4d: flags=p->flags.raw;dst=&p->attra0;mask=8;goto clear_mode;
case 0x4f: dst=(Vec4 *)p->attr44; mask=0x200; {u32 flags=p->flags.raw;flags=__builtin_allegrex_ins(flags,0,8,2);p->flags.raw=flags;} index=4; break;
case 0xe1: flags=p->flags.raw;dst=&p->attra0;mask=0x10;goto clear_mode;
default:return;
}
slot=(struct WeightRec*)((u32)(index*4)+(u32)p+0x50);weight=slot->value+delta; if(weight>1.0f) weight=1.0f; slot->value=weight;
delta/=weight;
if(index==2) quat_slerp(dst,dst,v,delta); else gmo_lerp_float_array(dst,dst,v,extra,delta);
{u32 f=p->flags.raw;f|=mask;f|=0x40000000;p->flags.raw=f;} if(weight>D_08956938) mask|=mask<<16; p->dirty|=mask;
}