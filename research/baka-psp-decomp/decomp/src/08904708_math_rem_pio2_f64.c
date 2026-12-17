/* Hypothesis: computing high-word subtraction inside setter sequences initial double stores before subu. */
extern char D_3FF921FB[];
extern char D_413921FB[];
extern char D_4002D97C[];
extern char D_3FE921FB[];
extern char D_7FFFFFFF[];
const f64 D_089556D8=8.47842766036889957e-32;
const f64 D_089556D0=2.02226624871116646e-21;
const f64 D_089556C8=2.02226624879595063e-21;
const f64 D_089556C0=6.07710050630396598e-11;
const f64 D_089556B8=6.07710050650619225e-11;
const f64 D_089556B0=1.57079632673412561e+0;
const f64 D_089556A8=6.36619772367581382e-1;
const f64 D_089556A0=1.67772160000000000e+7;
const f64 D_08955698=5.00000000000000000e-1;
const f64 D_08955690=0.00000000000000000e+0;
typedef union { f64 d; struct { u32 lo; s32 hi; } w; } DBits;

static __inline u32 high(f64 x){DBits b;b.d=x;return b.w.hi;}
static __inline u32 low(f64 x){DBits b;b.d=x;return b.w.lo;}
static __inline f64 setlow(f64 x,u32 v){DBits b;b.d=x;b.w.lo=v;return b.d;}
static __inline f64 sethigh(f64 x,u32 ix,s32 e){DBits b;b.d=x;b.w.hi=ix-(e<<20);return b.d;}
extern s32 D_08955610[],D_08955508[];
extern f64 math_abs_f64(f64);
extern s32 __kernel_rem_pio2(f64*,f64*,s32,s32,s32,s32*);
s32 math_rem_pio2_f64(f64 x,f64 *y) {
 f64 tx[3],z,t,r,w,fn;

 s32 hx,ix,n,i,j,e0,nx;
 hx=high(x); ix=hx&(s32)D_7FFFFFFF;
 if(ix<=(s32)D_3FE921FB){y[0]=x;y[1]=D_08955690;return 0;}
 if(ix<(s32)D_4002D97C){
 if(hx>0){z=x-D_089556B0;if(ix!=(s32)D_3FF921FB){y[0]=z-D_089556B8;y[1]=(z-y[0])-D_089556B8;}else{z-=D_089556C0;y[0]=z-D_089556C8;y[1]=(z-y[0])-D_089556C8;}return 1;}
 z=x+D_089556B0;if(ix!=(s32)D_3FF921FB){y[0]=z+D_089556B8;y[1]=(z-y[0])+D_089556B8;}else{z+=D_089556C0;y[0]=z+D_089556C8;y[1]=(z-y[0])+D_089556C8;}return -1;
 }
 if(ix<=(s32)D_413921FB){
 t=math_abs_f64(x);n=(s32)(t*D_089556A8+D_08955698);fn=(f64)n;
 r=t-fn*D_089556B0;w=fn*D_089556B8;
 if(n<32 && ix!=D_08955610[n-1]) y[0]=r-w;
 else{j=ix>>20;y[0]=r-w;i=j-((high(y[0])>>20)&0x7ff);
 if(i>16){t=r;w=fn*D_089556C0;r=t-w;w=fn*D_089556C8-((t-r)-w);y[0]=r-w;i=j-((high(y[0])>>20)&0x7ff);
 if(i>49){t=r;w=fn*D_089556D0;r=t-w;w=fn*D_089556D8-((t-r)-w);y[0]=r-w;}}}
 y[1]=(r-y[0])-w;
 if(hx<0){y[0]=-y[0];y[1]=-y[1];return -n;}return n;
 }
 if(ix>=0x7ff00000){y[0]=y[1]=D_08955690;return 0;}
 z=setlow(z,low(x));e0=(ix>>20)-1046;z=sethigh(z,ix,e0);
 for(i=0;i<2;i++){tx[i]=(f64)(s32)z;z=(z-tx[i])*D_089556A0;}
 tx[2]=z;nx=3;while(tx[nx-1]==D_08955690)nx--;
 n=__kernel_rem_pio2(tx,y,e0,nx,2,D_08955508);
 if(hx<0){y[0]=-y[0];y[1]=-y[1];return -n;}return n;
}

extern f64 __negdf2(f64);
