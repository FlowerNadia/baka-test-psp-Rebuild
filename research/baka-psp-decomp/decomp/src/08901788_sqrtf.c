typedef struct MathException {s32 type;char*name;f64 arg1,arg2,retval;s32 err;} MathException;
extern f32 math_sqrt_core_f32(f32);
extern s32 math_isnan_f32(f32),math_exception_unhandled(MathException*);
extern f64 soft_extend_f32_to_f64(f32),__divdf3(f64,f64);
extern f32 soft_truncate_f64_to_f32(f64);
extern s32 *libc_errno_location(void);
extern s32 D_08955270;extern char D_08955260[];extern f64 D_08955268;
f32 sqrtf(f32 x){f32 z=math_sqrt_core_f32(x);MathException e;s32 mode;
if(D_08955270!=-1 && !math_isnan_f32(x) && x<0.0f){
e.type=1;e.name=D_08955260;e.err=0;e.arg2=soft_extend_f32_to_f64(x);e.arg1=e.arg2;
mode=D_08955270;e.retval=mode==0?D_08955268:D_08955268/D_08955268;
if(mode==2)*libc_errno_location()=33;
else if(!math_exception_unhandled(&e))*libc_errno_location()=33;
if(e.err){volatile s32 err=e.err;s32*p=libc_errno_location();*p=err;}
return soft_truncate_f64_to_f32(e.retval);
}return z;}