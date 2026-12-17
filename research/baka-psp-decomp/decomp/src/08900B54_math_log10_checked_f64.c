typedef struct MathException {s32 type;char*name;volatile f64 arg1;f64 arg2,retval;s32 err;} MathException;
f64 math_log10_core_f64(f64);s32 math_isnan_f64(f64);s32 __cmpdf2(f64,f64);f64 __negdf2(f64);s32 math_exception_unhandled(MathException*);s32*libc_errno_location(void);
extern s32 D_08955270;extern char D_089551F8[];const f64 D_08955200=0.0;extern f64 D_08955208,D_08955C98;
f64 math_log10_checked_f64(f64 x){f64 z=math_log10_core_f64(x);MathException e;s32 mode;
if(D_08955270!=-1&&!math_isnan_f64(x)&&__cmpdf2(x,D_08955200)<=0){
e.name=D_089551F8;e.err=0;e.arg1=x;mode=D_08955270;e.arg2=x;
if(mode==0)e.retval=D_08955208;else e.retval=__negdf2(D_08955C98);
if(__cmpdf2(x,D_08955200)==0){e.type=2;if(mode==2)*libc_errno_location()=34;else if(!math_exception_unhandled(&e))*libc_errno_location()=33;}
else{e.type=1;if(mode==2)*libc_errno_location()=33;else if(!math_exception_unhandled(&e))*libc_errno_location()=33;}
s32 error=e.err;if(error){volatile s32 err=error;s32*p=libc_errno_location();*p=err;}
return e.retval;
}return z;}