typedef union { f32 f; s32 i; } FloatBits;
f32 math_sqrt_core_f32(f32 x) {
FloatBits in, out;
s32 ix,m,i,q,s,t;
u32 r;
in.f=x; ix=in.i;
if((ix&0x7f800000)==0x7f800000) return x*x+x;
if(ix<=0) {
if((ix&0x7fffffff)==0) return x;
if(ix<0) return (x-x)/(x-x);
}
m=ix>>23;
if(m==0) {
i=0;
while((ix&0x800000)==0){ix<<=1;i++;}
m-=i-1;
}
m-=127;
ix=(ix&0x7fffff)|0x800000;
if(m&1) ix+=ix;
m>>=1;
ix+=ix;
q=s=0;r=0x1000000;
while(r!=0) {
t=s+r;
if(t<=ix) {s=t+r;ix-=t;q+=r;}
ix+=ix;r>>=1;
}
if(ix!=0)q+=q&1;
ix=(q>>1)+0x3f000000;
ix+=m<<23;
out.i=ix;return out.f;
}