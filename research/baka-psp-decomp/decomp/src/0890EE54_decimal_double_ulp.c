typedef union {double d; struct{u32 lo; s32 hi;} w;} DoubleBits;
double decimal_double_ulp(double x){DoubleBits in,out;s32 e,n,k,v;in.d=x;e=(in.w.hi&0x7ff00000)-0x03400000;if(e>0){out.w.hi=e;out.w.lo=0;}else{n=-e;n=n>>20;if(n<20){out.w.hi=0x80000>>n;out.w.lo=0;}else{k=n-20;out.w.hi=0;v=1;if(k<31)v=1<<(31-k);out.w.lo=v;}}return out.d;}
