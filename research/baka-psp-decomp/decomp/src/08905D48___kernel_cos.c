typedef union {f64 value;struct{u32 lo;s32 hi;}word;} Double5D;
const f64 D_08955AF8=1.0000000000000000;
const f64 D_08955B00=0.041666666666666602;
const f64 D_08955B08=-0.0013888888888874110;
const f64 D_08955B10=0.000024801587289476729;
const f64 D_08955B18=-2.7557314351390663e-7;
const f64 D_08955B20=2.0875723212981748e-9;
const f64 D_08955B28=-1.1359647557788195e-11;
const f64 D_08955B30=0.50000000000000000;
const f64 D_08955B38=0.28125000000000000;
f64 __kernel_cos(f64 x,f64 y){Double5D u,q;f64 z,r,hz,a,b,qx; s32 ix,small;u.value=x;ix=u.word.hi&0x7fffffff;
if(ix<0x3e400000){if((s32)x==0)return D_08955AF8;}
z=x*x;
r=z*(D_08955B00+z*(D_08955B08+z*(D_08955B10+z*(D_08955B18+z*(D_08955B20+z*D_08955B28)))));
small=ix<0x3fd33333;hz=D_08955B30*z;
r=z*r-x*y;
if(small)return D_08955AF8-(hz-r);
if(ix>0x3fe90000)qx=D_08955B38;else{q.word.hi=ix-0x200000;q.word.lo=0;qx=q.value;}
a=hz-qx;b=D_08955AF8-qx;return b-(a-r);
}