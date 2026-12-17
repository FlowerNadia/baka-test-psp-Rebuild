f32 math_kernel_sin_f32(f32 x, f32 y, s32 iy) {
extern s32 D_7FFFFFFF;
s32 ix; volatile f32 sp0; f32 z,v,r;
sp0=x; ix=*(volatile s32*)&sp0; ix &= (s32)&D_7FFFFFFF;
if(ix<0x32000000) { if((s32)x==0) return x; }
z=x*x; v=z*x;
r=0.008333334f+z*(-0.0001984127f+z*(0.0000027557314f+z*(-2.505076e-8f+z*1.589691e-10f)));
if(iy==0) return x+v*(-0.16666667f+z*r);
return x-((z*(0.5f*y-v*r)-y)-v*-0.16666667f);
}