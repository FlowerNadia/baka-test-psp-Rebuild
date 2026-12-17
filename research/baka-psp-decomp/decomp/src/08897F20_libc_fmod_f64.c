typedef union {u64 bits;f64 value; struct {u32 lo; s32 hi;} w;} DoubleBits;
extern f64 D_08949A68[2];
extern u32 D_7FFFFFFF,D_FFFFF;
extern f64 __muldf3(f64,f64),__divdf3(f64,f64);
f64 libc_fmod_f64(f64 x,f64 y) {
DoubleBits a,b;
s32 hx,hy,sx,iy,ix,i,j,n,hz;u32 lx,ly,lz;
a.value=x;
hx=a.w.hi;lx=a.w.lo;b.value=y;hy=b.w.hi;ly=b.w.lo;
sx=hx&0x80000000;hx^=sx;hy&=(u32)&D_7FFFFFFF;
if((hy|ly)!=0 && hx<0x7ff00000 && (u32)(hy|((ly|-ly)>>31))<=0x7ff00000U) {
if(hy>=hx)goto compare;
goto main;
}
{
f64 v=__muldf3(x,y);return __divdf3(v,v);
}
compare:
if(hx<hy || lx<ly)goto done;
if(lx==ly)return D_08949A68[(u32)sx>>31];
main:
if(hx<0x100000) {
if(hx==0) {i=lx;ix=-1043;for(;i>0;i<<=1)ix--;}
else {i=hx<<11;ix=-1022;for(;i>0;i<<=1)ix--;}
}else ix=(hx>>20)-1023;
if(hy<0x100000) {
if(hy==0){j=ly;iy=-1043;for(;j>0;j<<=1)iy--;}
else {j=hy<<11;iy=-1022;for(;j>0;j<<=1)iy--;}
}else iy=(hy>>20)-1023;
if(ix>=-1022)hx=(hx&(u32)&D_FFFFF)|0x100000;
else {
n=-1022-ix;
if(n<32){hx=(hx<<n)|(lx>>(32-n));lx<<=n;}
else {hx=lx<<(n-32);lx=0;}
}
if(iy>=-1022)hy=(hy&(u32)&D_FFFFF)|0x100000;
else {
n=-1022-iy;
if(n<32){hy=(hy<<n)|(ly>>(32-n));ly<<=n;}
else {hy=ly<<(n-32);ly=0;}
}
n=ix-iy;
while(n--) {
hz=hx-hy;lz=lx-ly;if(lx<ly)hz--;
if(hz<0){hx=hx+hx+(lx>>31);lx=lx+lx;}
else {
if((hz|lz)==0)return D_08949A68[(u32)sx>>31];
hx=hz+hz+(lz>>31);lx=lz+lz;
}
}
hz=hx-hy;lz=lx-ly;if(lx<ly)hz--;
if(hz>=0){hx=hz;lx=lz;}
if((hx|lx)==0)return D_08949A68[(u32)sx>>31];
while(hx<0x100000){hx=hx+hx+(lx>>31);lx=lx+lx;iy--;}
if(iy>=-1022) {
DoubleBits normal;hx=(hx-0x100000)|((iy+1023)<<20);normal.w.hi=hx|sx;normal.w.lo=lx;x=normal.value;
} else {
n=-1022-iy;
if(n<21){lx=(lx>>n)|(hx<<(32-n));hx=hx>>n;}
else if(n<32){lx=(hx<<(32-n))|(lx>>n);hx=sx;}
else {lx=hx>>(n-32);hx=sx;}
{DoubleBits r;r.w.hi=hx|sx;r.w.lo=lx;x=r.value;}
}
return x;
done:return x;
}