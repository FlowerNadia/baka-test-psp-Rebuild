extern f32 math_copysign_f32(f32,f32);
typedef union {f32 f;s32 i;} FloatBits;
f32 math_scalbn_f32(f32 x,s32 n){
FloatBits a,b,c,d;
s32 bits,k;
a.f=x;bits=a.i;k=(bits&0x7f800000)>>23;
if(k==0){
if((bits&0x7fffffff)==0)return x;
x*=33554432.0f;b.f=x;bits=b.i;k=((bits&0x7f800000)>>23)-25;
if(n< -50000)return x*1.0e-30f;
}
if(k==255)return x+x;
k+=n;
if(k>254)return 1.0e30f*math_copysign_f32(1.0e30f,x);
if(k>0){c.i=(bits&0x807fffff)|(k<<23);return c.f;}
if(k< -24){
if(n>50000)return 1.0e30f*math_copysign_f32(1.0e30f,x);
return 1.0e-30f*math_copysign_f32(1.0e-30f,x);
}
k+=25;d.i=(bits&0x807fffff)|(k<<23);return d.f*2.98023223876953125e-8f;
}