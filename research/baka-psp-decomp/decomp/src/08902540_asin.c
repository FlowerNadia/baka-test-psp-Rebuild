extern f64 __muldf3(f64,f64),__adddf3(f64,f64),__subdf3(f64,f64),__divdf3(f64,f64),math_sqrt_core_f64(f64),math_abs_f64(f64),__negdf2(f64);
extern s32 __cmpdf2(f64,f64);
const f64 D_08955310=1;
const f64 D_08955318=1e+300;
const f64 D_08955320=1.5707963267948966;
const f64 D_08955328=6.123233995736766e-17;
const f64 D_08955330=0.7853981633974483;
const f64 D_08955338=0.16666666666666666;
const f64 D_08955340=-0.3255658186224009;
const f64 D_08955348=0.20121253213486293;
const f64 D_08955350=-0.04005553450067941;
const f64 D_08955358=0.0007915349942898145;
const f64 D_08955360=0.00003479331075960212;
const f64 D_08955368=-2.403394911734414;
const f64 D_08955370=2.0209457602335057;
const f64 D_08955378=-0.6882839716054533;
const f64 D_08955380=0.07703815055590194;
const f64 D_08955388=0;
const f64 D_08955390=0.5;
const f64 D_08955398=2;
#define A(x,y) ((x)+(y))
#define M(x,y) ((x)*(y))
#define S(x,y) ((x)-(y))
#define Q __divdf3
f64 asin(f64 x){
union {f64 d;struct {u32 lo;s32 hi;}w;} xb,copy,wb;
extern char D_7FFFFFFF[],D_3FEF3333[];s32 hx,ix;f64 t,p,q,c,r,s,w,one;
xb.d=x;hx=xb.w.hi;ix=hx&(s32)D_7FFFFFFF;
if(ix>=0x3ff00000){copy.d=x;if(((ix-0x3ff00000)|copy.w.lo)==0){f64 result;result=__adddf3(__muldf3(x,D_08955320),__muldf3(x,D_08955328));return result;}else return Q(D_08955388,D_08955388);}
one=D_08955310;
if(ix<0x3fe00000){
if(ix<0x3e400000){if(A(x,D_08955318)>one)return x;}else t=M(x,x);
p=M(t,A(M(t,A(M(t,A(M(t,A(M(t,A(M(t,D_08955360),D_08955358)),D_08955350)),D_08955348)),D_08955340)),D_08955338));q=A(M(t,A(M(t,A(M(t,A(M(t,D_08955380),D_08955378)),D_08955370)),D_08955368)),one);return A(x,M(Q(p,q),x));
}
t=M(S(one,math_abs_f64(x)),D_08955390);
p=M(t,A(M(t,A(M(t,A(M(t,A(M(t,A(M(t,D_08955360),D_08955358)),D_08955350)),D_08955348)),D_08955340)),D_08955338));q=A(M(t,A(M(t,A(M(t,A(M(t,D_08955380),D_08955378)),D_08955370)),D_08955368)),one);s=math_sqrt_core_f64(t);
if(ix>=(s32)D_3FEF3333){w=Q(p,q);t=S(D_08955320,S(M(A(s,M(s,w)),D_08955398),D_08955328));}
else{wb.d=s;wb.w.lo=0;w=wb.d;c=Q(S(t,M(w,w)),A(s,w));r=Q(p,q);p=S(M(M(s,D_08955398),r),S(D_08955328,M(c,D_08955398)));q=S(D_08955330,M(w,D_08955398));t=S(D_08955330,S(p,q));}
if(hx>0)return t;return __negdf2(t);
}
