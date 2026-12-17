typedef union { f64 d; struct {u32 lo; s32 hi;} w;} RBits;
extern f64 D_08955278[2]; extern char D_000FFFFF, D_7FFFFFFF;
extern f64 __adddf3(f64,f64);
extern f64 __subdf3(f64,f64);
f64 math_rint_f64(f64 x){s32 hi,lo,j,sign;u32 mask;f64 w,t;RBits a,b,c,d,e;
a.d=x;hi=a.w.hi;lo=a.w.lo;j=(hi>>20)&0x7ff;sign=(hi>>31)&1;j-=0x3ff;
if(j<20){if(j<0){if(((hi&(s32)&D_7FFFFFFF)|lo)==0)return x;lo|=hi&(s32)&D_000FFFFF;hi&=0xfffe0000;hi|=((u32)(lo|-lo)>>12)&0x80000;b.d=x;b.w.hi=hi;{f64 y=b.d;w=D_08955278[sign];t=(w+y)-w;}c.d=t;d.d=t;d.w.hi=(c.w.hi&(s32)&D_7FFFFFFF)|(sign<<31);return d.d;}
mask=(s32)&D_000FFFFF>>j;if(((hi&mask)|lo)==0)return x;mask>>=1;{s32 test=(hi&mask)|lo;w=D_08955278[sign];if(test!=0){if(j==19)lo=0x40000000;else hi=(hi&~mask)|(0x20000>>j);}}}
else if(j>51){if(j==1024)return x+x;return x;}
else {mask=0xffffffffU>>(j-20);if((lo&mask)==0)return x;mask>>=1;{s32 test=lo&mask;w=D_08955278[sign];if(test)lo=(lo&~mask)|(0x40000000>>(j-20));}}
e.w.hi=hi;e.w.lo=lo;return (w+e.d)-w;}
