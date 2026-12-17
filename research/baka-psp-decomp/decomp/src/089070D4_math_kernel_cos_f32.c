extern s32 D_7FFFFFFF,D_3E99999A;
f32 math_kernel_cos_f32(f32 x,f32 y) {
 union {f32 f;s32 i;} sp0; volatile s32 sp4; s32 ix; f32 z,r,hz,cor,q;
 sp0.f=x; ix=sp0.i; ix &= (s32)&D_7FFFFFFF;
 if(ix<0x32000000) { if((s32)x==0) return 1.0f; }
 z=x*x;
 cor=x*y;
 hz=0.5f*z;
 r=z*(0.041666668f+z*(-0.0013888889f+z*(0.000024801588f+z*(-0.00000027557314f+z*(2.0875723e-9f+z*-1.1359648e-11f)))));
 cor=z*r-cor;
 if(ix<(s32)&D_3E99999A) return 1.0f-(hz-cor);
 if(ix>0x3f480000) q=0.28125f;
 else { sp4=ix-0x01000000; q=*(volatile f32*)&sp4; }
 hz=hz-q; r=1.0f-q;
 return r-(hz-cor);
}