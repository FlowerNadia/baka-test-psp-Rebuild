s32 math_rem_pio2_f32(f32,f32*);f32 math_kernel_cos_f32(f32,f32);f32 math_kernel_sin_f32(f32,f32,s32);
f32 math_sin_f32(f32 x){f32 y[2];union {f32 f;s32 i;}u;s32 ix,n;u.f=x;ix=u.i&0x7fffffff;
if(ix<=0x3f490fd8)return math_kernel_sin_f32(x,0.0f,0);
else if(ix>=0x7f800000)return 0.0f;
else {n=math_rem_pio2_f32(x,y);switch(n&3){case 0:return math_kernel_sin_f32(y[0],y[1],1);case 1:return math_kernel_cos_f32(y[0],y[1]);case 2:return -math_kernel_sin_f32(y[0],y[1],1);default:return -math_kernel_cos_f32(y[0],y[1]);}}}