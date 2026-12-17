/* identical to math_acos_checked_f64 (matched), with its names changed by decompdecomp */
typedef struct MathException { s32 type; char *name; f64 arg1,arg2,retval; s32 err; } MathException;
extern f64 asin(f64);
extern f64 math_abs_f64(f64);
extern s32 math_isnan_f64(f64);
extern s32 __cmpdf2(f64,f64);
extern s32 math_exception_unhandled(MathException *);
extern s32 *libc_errno_location(void);
extern s32 D_08955270;
extern char D_089551E0[];
extern f64 D_089551E8,D_089551F0;
f64 math_asin_checked_f64(f64 x) {
 f64 z=asin(x); MathException e;
 if(D_08955270!=-1 && !math_isnan_f64(x) && __cmpdf2(math_abs_f64(x),D_089551E8)>0) {
 e.type=1;e.name=D_089551E0;e.err=0;e.arg2=x;e.arg1=x;e.retval=D_089551F0;
 if(D_08955270==2) *libc_errno_location()=33;
 else if(!math_exception_unhandled(&e)) *libc_errno_location()=33;
 if(e.err) { volatile s32 err=e.err; s32 *p=libc_errno_location(); *p=err; }
 return e.retval;
 } return z;
}