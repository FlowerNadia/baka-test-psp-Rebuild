extern char D_7FFFFFFF;
const f64 D_08955BC8=0.50000000000000000;
const f64 D_08955BD0=-0.16666666666666632;
const f64 D_08955BD8=0.0083333333333224895;
const f64 D_08955BE0=-0.00019841269829857949;
const f64 D_08955BE8=0.0000027557313707070068;
const f64 D_08955BF0=-2.5050760253406863e-8;
const f64 D_08955BF8=1.5896909952115501e-10;
f64 kernel_sin(f64 x,f64 y,s32 iy){
union {f64 d;s32 w[2];} ux; s32 ix;f64 z,v,r;ux.d=x;ix=ux.w[1]&(s32)&D_7FFFFFFF;
if(ix<0x3e400000)if((s32)x==0)return x;
z=x*x;v=z*x;
r=z*(z*(z*(z*D_08955BF8+D_08955BF0)+D_08955BE8)+D_08955BE0)+D_08955BD8;
if(iy==0)return x+v*(z*r+D_08955BD0);
return x-((z*(y*D_08955BC8-v*r)-y)-v*D_08955BD0);
}