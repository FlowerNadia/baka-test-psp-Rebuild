extern s32 math_rem_pio2_f64(f64,f64*);
extern f64 __kernel_cos(f64,f64),kernel_sin(f64,f64,s32),__negdf2(f64);
extern f64 D_089551B8;
f64 math_cos_f64(f64 x) {
f64 y[2];s32 n,ix;
union {f64 d; s32 w[2];} u;
u.d=x;ix=u.w[1]&0x7fffffff;
if(ix<=0x3fe921fb) return __kernel_cos(x,D_089551B8);
else if(ix>=0x7ff00000) return D_089551B8;
else {n=math_rem_pio2_f64(x,y);switch(n&3){
case 0:return __kernel_cos(y[0],y[1]);
case 1:return __negdf2(kernel_sin(y[0],y[1],1));
case 2:return __negdf2(__kernel_cos(y[0],y[1]));
default:return kernel_sin(y[0],y[1],1);
}}
}