/* identical to natural_log_f64 (matched), with its names changed by decompdecomp */
typedef union {f64 d;s32 w[2];} DB6;
extern u8 D_7FFFFFFF[],D_FFFFF[],D_95F64[],D_6147A[],D_6B851[];
extern f64 D_08949A78,D_08949A80,D_08949A88,D_08949A90,D_08949A98,D_08949AA0,D_08949AA8,D_08949AB0,D_08949AB8,D_08949AC0,D_08949AC8,D_08949AF0,D_08949A60,D_08949AF8,D_08949B00,D_08949B08;
extern f64 __muldf3(f64,f64),__adddf3(f64,f64),__subdf3(f64,f64),__divdf3(f64,f64);
extern s32 __cmpdf2(f64,f64);
f64 libc_natural_log_f64(f64 x){
DB6 a,b,c; s32 hx,lx,k,i,j; f64 f,s,z,w,t1,t2,R,hfsq,dk;
a.d=x;hx=a.w[1];lx=a.w[0];k=0;
if(hx<0x100000){
if(((hx&(s32)D_7FFFFFFF)|lx)==0)return D_08949AF0/D_08949AC8;
if(hx<0)return D_08949AC8/D_08949AC8;
k=-54;x=__muldf3(x,D_08949A88);b.d=x;hx=b.w[1];
}
if(hx>=0x7ff00000)return x+x;
k+=(hx>>20)-1023;
hx&=(s32)D_FFFFF;
i=(hx+(s32)D_95F64)&0x100000;
c.d=x;c.w[1]=hx|(i^0x3ff00000);x=c.d;
k+=i>>20;f=x-D_08949A60;
if(((hx+2)&(s32)D_FFFFF)<3){
{f64 zero=D_08949AC8;
if(__cmpdf2(f,zero)==0){
if(k==0)return zero;
dk=(f64)k;return __muldf3(dk,D_08949A78)+__muldf3(dk,D_08949A80);
}
}
R=__muldf3(f*f,D_08949B00-__muldf3(f,D_08949AF8));
if(k==0)return f-R;
dk=(f64)k;return __muldf3(dk,D_08949A78)-((R-__muldf3(dk,D_08949A80))-f);
}
s=f/__adddf3(f,D_08949B08);
dk=(f64)k;
z=s*s;
i=hx-(s32)D_6147A;
w=z*z;
j=(s32)D_6B851-hx;
t1=w*__adddf3(w*__adddf3(__muldf3(w,D_08949AB8),D_08949AA8),D_08949A98);
t2=z*__adddf3(w*__adddf3(w*__adddf3(__muldf3(w,D_08949AC0),D_08949AB0),D_08949AA0),D_08949A90);
i|=j;
R=t1+t2;
if(i>0){
hfsq=__muldf3(f,D_08949B00)*f;
if(k==0)return f-(hfsq-s*(hfsq+R));
return __muldf3(dk,D_08949A78)-((hfsq-(s*(hfsq+R)+__muldf3(dk,D_08949A80)))-f);
}
if(k==0)return f-s*(f-R);
return __muldf3(dk,D_08949A78)-((s*(f-R)-__muldf3(dk,D_08949A80))-f);
}