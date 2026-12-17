typedef union {f32 f;s32 i;u32 u;} Bits;
extern u8 D_7FFFFFFF[],D_3F490FD8[],D_4016CBE4[],D_3FC90FD0[],D_43490F80[];
extern s32 D_08955A48[],D_08955730[];
extern f32 math_abs_f32(f32);
extern s32 math_kernel_rem_pio2_f32(f32*,f32*,s32,s32,s32,s32*);
s32 math_rem_pio2_f32(f32 *y,f32 x){
 f32 tx[3];Bits ux,uy,uy2,uz; s32 hx,ix,n,e,i;f32 z,w,t,r,fn;f32 *p;
 ux.f=x;hx=ux.i;ix=hx&(s32)D_7FFFFFFF;
 if(ix<=(s32)D_3F490FD8){y[0]=x;y[1]=0.0f;return 0;}
 if(ix<(s32)D_4016CBE4){
 f32 halfpi=1.5707855f;ix&=~15;
 if(hx>0){z=x-halfpi;
 if(ix!=(s32)D_3FC90FD0){y[0]=z-0.000010804334f;y[1]=(z-y[0])-0.000010804334f;}
 else{z-=0.000010804273f;y[0]=z-6.0771e-11f;y[1]=(z-y[0])-6.0771e-11f;}return 1;
 }else{z=x+1.5707855f;
 if(ix!=(s32)D_3FC90FD0){y[0]=z+0.000010804334f;y[1]=(z-y[0])+0.000010804334f;}
 else{z+=0.000010804273f;y[0]=z+6.0771e-11f;y[1]=(z-y[0])+6.0771e-11f;}return -1;}
 }
 if(ix<=(s32)D_43490F80){
 t=math_abs_f32(x);n=(s32)(t*0.6366198f+0.5f);fn=(f32)n;
 r=t-fn*1.5707855f;w=fn*0.000010804334f;
 if(n<32&&(ix&~255)!=D_08955A48[n-1])y[0]=r-w;
 else{
 y[0]=r-w;e=ix>>23;uy.f=y[0];i=e-((uy.u>>23)&255);
 if(i>=9){t=r;w=fn*0.000010804273f;r=t-w;w=fn*6.0771e-11f-((t-r)-w);y[0]=r-w;uy2.f=y[0];i=e-((uy2.u>>23)&255);
 if(i>=26){t=r;w=fn*6.0770944e-11f;r=t-w;w=fn*6.123234e-17f-((t-r)-w);y[0]=r-w;}
 }}
 y[1]=(r-y[0])-w;
 if(hx<0){y[0]=-y[0];y[1]=-y[1];return -n;}return n;
 }
 if(ix>=0x7f800000){y[1]=0.0f;y[0]=0.0f;return 0;}
 e=(ix>>23)-134;uz.i=ix-(e<<23);z=uz.f;
 for(i=0;i<2;i++){tx[i]=(f32)(s32)z;z=(z-tx[i])*256.0f;}
 tx[2]=z;n=3;p=tx+3;while(p[-1]==0.0f){p--;n--;}
 n=math_kernel_rem_pio2_f32(tx,y,e,n,2,D_08955730);
 if(hx<0){y[0]=-y[0];y[1]=-y[1];return -n;}return n;
}