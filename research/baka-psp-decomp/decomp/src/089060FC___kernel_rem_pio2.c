extern s32 D_08955B40[4];
extern f64 D_08955B50[8];
const f64 D_08955B90 = 0.0;
const f64 D_08955B98 = 1.0;
const f64 D_08955BA0 = 16777216.0;
const f64 D_08955BA8 = 5.9604644775390625e-8;
const f64 D_08955BB0 = 0.125;
const f64 D_08955BB8 = 8.0;
const f64 D_08955BC0 = 0.5;
extern f64 __adddf3(f64,f64),__subdf3(f64,f64),__muldf3(f64,f64);
extern f64 __floatsidf(s32),__negdf2(f64),math_scalbn_f64(f64,s32),math_floor_f64(f64);
extern s32 __fixdfsi(f64),__cmpdf2(f64,f64);
#define A(a,b) __adddf3(a,b)
#define S(a,b) __subdf3(a,b)
#define M(a,b) __muldf3(a,b)
#define I(a) __fixdfsi(a)
#define F(a) __floatsidf(a)
#define C(a,b) __cmpdf2(a,b)
s32 __kernel_rem_pio2(f64 *x,f64 *y,s32 e0,s32 nx,s32 prec,s32 *ipio2) {
s32 iq[20];f64 f[20],fq[20],q[20];
s32 jz,jx,jv,jp,jk,carry,n,ih,i,j,k,m,q0;
f64 z,fw;
jk=D_08955B40[prec];jp=jk;jx=nx-1;
jv=(e0-3)/24;if(jv<0)jv=0;
q0=e0-24*(jv+1);j=jv-jx;m=jx+jk;
for(i=0;i<=m;i++,j++)f[i]=j<0?D_08955B90:F(ipio2[j]);
for(i=0;i<=jk;i++){fw=D_08955B90;for(j=0;j<=jx;j++)fw=A(fw,M(x[j],f[jx+i-j]));q[i]=fw;}
jz=jk;
recompute:
for(i=0,j=jz,z=q[jz];j>0;i++,j--){fw=F(I(M(z,D_08955BA8)));iq[i]=I(S(z,M(fw,D_08955BA0)));z=A(q[j-1],fw);}
z=math_scalbn_f64(z,q0);z=S(z,M(math_floor_f64(M(z,D_08955BB0)),D_08955BB8));
n=__fixdfsi(z);z=S(z,F(n));ih=0;
if(q0>0){i=iq[jz-1]>>(24-q0);n+=i;iq[jz-1]-=i<<(24-q0);ih=iq[jz-1]>>(23-q0);}
else if(q0==0)ih=iq[jz-1]>>23;
else if(C(z,D_08955BC0)>=0)ih=2;
if(ih>0){
n+=1;carry=0;
for(i=0;i<jz;i++){j=iq[i];if(carry==0){if(j!=0){carry=1;iq[i]=0x1000000-j;}}else iq[i]=0xFFFFFF-j;}
if(q0>0){switch(q0){case 1:iq[jz-1]&=0x7FFFFF;break;case 2:iq[jz-1]&=0x3FFFFF;break;}}
if(ih==2){z=S(D_08955B98,z);if(carry!=0)z=S(z,math_scalbn_f64(D_08955B98,q0));}
}
if(C(z,D_08955B90)==0){
j=0;for(i=jz-1;i>=jk;i--)j|=iq[i];
if(j==0){
for(k=1;iq[jk-k]==0;k++);
for(i=jz+1;i<=jz+k;i++){f[jx+i]=F(ipio2[jv+i]);fw=D_08955B90;for(j=0;j<=jx;j++)fw=A(fw,M(x[j],f[jx+i-j]));q[i]=fw;}
jz+=k;goto recompute;
}}
if(C(z,D_08955B90)==0){jz--;q0-=24;while(iq[jz]==0){jz--;q0-=24;}}
else{
z=math_scalbn_f64(z,-q0);
{ s32 *out=&iq[jz];
if(C(z,D_08955BA0)>=0){fw=F((s32)(z*D_08955BA8));*out=(s32)(z-fw*D_08955BA0);jz++;q0+=24;iq[jz]=(s32)fw;}
else *out=(s32)z;
}
}
fw=math_scalbn_f64(D_08955B98,q0);
for(i=jz;i>=0;i--){q[i]=M(fw,F(iq[i]));fw=M(fw,D_08955BA8);}
for(i=jz;i>=0;i--){fw=D_08955B90;for(k=0;k<=jp&&k<=jz-i;k++)fw=A(fw,M(D_08955B50[k],q[i+k]));fq[jz-i]=fw;}
switch(prec){
case 0:
fw=D_08955B90;for(i=jz;i>=0;i--)fw+=fq[i];y[0]=ih==0?fw:-fw;break;
case 1:case 2:
fw=D_08955B90;for(i=jz;i>=0;i--)fw+=fq[i];y[0]=ih==0?fw:-fw;
fw=fq[0]-fw;for(i=1;i<=jz;i++)fw+=fq[i];y[1]=ih==0?fw:-fw;break;
case 3:
for(i=jz;i>0;i--){fw=fq[i-1]+fq[i];fq[i]+=fq[i-1]-fw;fq[i-1]=fw;}
for(i=jz;i>1;i--){fw=fq[i-1]+fq[i];fq[i]+=fq[i-1]-fw;fq[i-1]=fw;}
for(fw=D_08955B90,i=jz;i>=2;i--)fw+=fq[i];
if(ih==0){y[0]=fq[0];y[1]=fq[1];y[2]=fw;}else{y[0]=-fq[0];y[1]=-fq[1];y[2]=-fw;}
break;
}
return n&7;
}
