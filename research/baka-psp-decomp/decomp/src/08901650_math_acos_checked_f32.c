typedef struct MathException {s32 type;char*name;f64 arg1,arg2,retval;s32 err;} MathException;
extern f32 math_acos_core_f32(f32),math_abs_f32(f32);
extern s32 math_isnan_f32(f32),math_exception_unhandled(MathException*);
extern f64 soft_extend_f32_to_f64(f32);
extern f32 soft_truncate_f64_to_f32(f64);
extern s32 *libc_errno_location(void);
extern s32 D_08955270;extern char D_08955250[];extern f64 D_08955258;
f32 math_acos_checked_f32(f32 x){
f32 z=math_acos_core_f32(x);MathException e;
if(D_08955270!=-1 && !math_isnan_f32(x) && !(math_abs_f32(x)<=1.0f)){
e.type=1;e.name=D_08955250;e.err=0;e.arg2=soft_extend_f32_to_f64(x);e.arg1=e.arg2;e.retval=D_08955258;
if(D_08955270==2)*libc_errno_location()=33;
else if(!math_exception_unhandled(&e))*libc_errno_location()=33;
if(e.err){volatile s32 err=e.err;s32*p=libc_errno_location();*p=err;}
return soft_truncate_f64_to_f32(e.retval);
}
return z;
}