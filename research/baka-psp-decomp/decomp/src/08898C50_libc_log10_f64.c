extern double libc_natural_log_f64(double),__adddf3(double,double),__muldf3(double,double),__divdf3(double,double),__floatsidf(s32);
extern double D_08949A88,D_08949AC8,D_08949AD0,D_08949AD8,D_08949AE0,D_08949AF0;
extern char D_7FFFFFFF,D_FFFFF;
double libc_log10_f64(double x) {
 union {double d; s32 w[2];} u,v,w;
 s32 hx,lx,k,i;
 double y,z;
 u.d=x; hx=u.w[1]; lx=u.w[0]; k=0;
 if(hx<0x100000) {
  if(((hx&(s32)&D_7FFFFFFF)|lx)==0) return __divdf3(D_08949AF0,D_08949AC8);
  if(hx<0) return __divdf3(D_08949AC8,D_08949AC8);
  k-=54; x=__muldf3(x,D_08949A88);
  v.d=x; hx=v.w[1];
 }
 if(hx>=0x7ff00000) return __adddf3(x,x);
 k+=(hx>>20)-1023;
 i=((u32)k&0x80000000)>>31;
 hx=(hx&(s32)&D_FFFFF)|((1023-i)<<20);
 y=__floatsidf(k+i);
 w.d=x; w.w[1]=hx; x=w.d;
 z=__adddf3(__muldf3(y,D_08949AE0),__muldf3(libc_natural_log_f64(x),D_08949AD0));
 return __adddf3(z,__muldf3(y,D_08949AD8));
}