const f64 D_08955288 = 1.0000000000000000;
const f64 D_08955290 = 3.1415926535897931;
const f64 D_08955298 = 1.5707963267948966;
const f64 D_089552A0 = 6.1232339957367660e-17;
const f64 D_089552A8 = 0.16666666666666666;
const f64 D_089552B0 = -0.32556581862240092;
const f64 D_089552B8 = 0.20121253213486293;
const f64 D_089552C0 = -0.040055534500679411;
const f64 D_089552C8 = 0.00079153499428981453;
const f64 D_089552D0 = 0.000034793310759602117;
const f64 D_089552D8 = -2.4033949117344142;
const f64 D_089552E0 = 2.0209457602335057;
const f64 D_089552E8 = -0.68828397160545329;
const f64 D_089552F0 = 0.077038150555901935;
const f64 D_089552F8 = 0.0000000000000000;
const f64 D_08955300 = 0.50000000000000000;
const f64 D_08955308 = 2.0000000000000000;
extern char D_7FFFFFFF;
typedef union {f64 d;struct{u32 lo;s32 hi;}w;} DB;
extern f64 math_sqrt_core_f64(f64);
extern f64 __muldf3(f64,f64),__adddf3(f64,f64),__subdf3(f64,f64),__divdf3(f64,f64);
#define M __muldf3
#define A __adddf3
#define S __subdf3
#define D __divdf3
f64 acos_double(f64 x){f64 z,p,q,r,w,s,c,df;DB in,low,cut;s32 hx,ix;in.d=x;hx=in.w.hi;ix=hx&(s32)&D_7FFFFFFF;
if(ix>=0x3ff00000){low.d=x;if(((ix-0x3ff00000)|low.w.lo)==0){if(hx>0)return D_089552F8;else return D_08955290;}return D(D_089552F8,D_089552F8);}
if(ix<0x3fe00000){if(ix<=0x3c600000)return D_08955298;z=M(x,x);p=M(z,A(M(z,A(M(z,A(M(z,A(M(z,A(M(z,D_089552D0),D_089552C8)),D_089552C0)),D_089552B8)),D_089552B0)),D_089552A8));q=A(M(z,A(M(z,A(M(z,A(M(z,D_089552F0),D_089552E8)),D_089552E0)),D_089552D8)),D_08955288);r=D(p,q);r=r*x;r=S(D_089552A0,r);r=x-r;return S(D_08955298,r);}
if(hx<0){z=M(A(x,D_08955288),D_08955300);p=M(z,A(M(z,A(M(z,A(M(z,A(M(z,A(M(z,D_089552D0),D_089552C8)),D_089552C0)),D_089552B8)),D_089552B0)),D_089552A8));q=A(M(z,A(M(z,A(M(z,A(M(z,D_089552F0),D_089552E8)),D_089552E0)),D_089552D8)),D_08955288);s=math_sqrt_core_f64(z);r=D(p,q);w=S(M(r,s),D_089552A0);w=A(s,w);w=w*D_08955308;return S(D_08955290,w);}
z=M(S(D_08955288,x),D_08955300);s=math_sqrt_core_f64(z);cut.d=s;cut.w.lo=0;df=cut.d;c=D(S(z,M(df,df)),A(df,s));p=M(z,A(M(z,A(M(z,A(M(z,A(M(z,A(M(z,D_089552D0),D_089552C8)),D_089552C0)),D_089552B8)),D_089552B0)),D_089552A8));q=A(M(z,A(M(z,A(M(z,A(M(z,D_089552F0),D_089552E8)),D_089552E0)),D_089552D8)),D_08955288);r=D(p,q);w=A(M(r,s),c);return M(A(df,w),D_08955308);}
