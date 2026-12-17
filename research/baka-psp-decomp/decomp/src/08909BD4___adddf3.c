typedef struct{u32 a;void*start;u32*commands;} GuCtx;extern GuCtx*D_08AE9C88;
void gu_emit_signal_sync(void){u32*p=D_08AE9C88->commands;u32*q=p+1;*p=0x0e080000;D_08AE9C88->commands=q+3;q[1]=0x0f000000;q[2]=0x0c000000;q[0]=0x0c000000;}
typedef union{u64 v;u32 words[4];} FPInput;
typedef struct {s32 kind,sign,exp;u32 rest[5];} FPParts;
extern void __unpack_d(void*,FPParts*);
extern FPParts*soft_double_add_parts(FPParts*,FPParts*,FPParts*);
extern f64 soft_pack_f64(FPParts*);
f64 __subdf3(u64 a,u64 b){FPParts x,y,z;FPInput aa,bb;aa.v=a;bb.v=b;__unpack_d(&aa,&x);__unpack_d(&bb,&y);y.sign^=1;return soft_pack_f64(soft_double_add_parts(&x,&y,&z));}
f64 __adddf3(u64 a,u64 b){FPParts x,y,z;FPInput aa,bb;bb.v=b;aa.v=a;__unpack_d(&aa,&x);__unpack_d(&bb,&y);return soft_pack_f64(soft_double_add_parts(&x,&y,&z));}
typedef struct {s32 kind,sign,exp;u32 mant;} FPFloat;
extern void soft_unpack_f32(f32*,FPFloat*);
extern f64 soft_make_f64(s32,s32,s32,u64);
f64 soft_extend_f32_to_f64(f32 a){FPFloat x;f32 aa=a;soft_unpack_f32(&aa,&x);return soft_make_f64(x.kind,x.sign,x.exp,(u64)x.mant<<30);}
