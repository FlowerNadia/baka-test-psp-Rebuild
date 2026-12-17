static __inline u32 jam8(u32 f,s32 shift){u32 low=f&((1U<<shift)-1);u32 high=f>>shift;return high|(low!=0);}
typedef struct FPparts {u32 cls,sign;s32 exp;u32 frac;} FPparts;
typedef union FPbits {float f;struct {u32 frac:23,exp:8,sign:1;} b;} FPbits;
f32 soft_pack_f32(FPparts *p) {
u32 cls=p->cls,frac=p->frac,sign=p->sign; s32 exp=0;
FPbits out;
if(cls<2){frac|=0x100000;exp=255;}
else if((cls^4)==0){exp=255;frac=0;}
else if((cls^2)==0){frac=0;}
else if(frac!=0) {
s32 e=p->exp;
if(e< -126){
s32 shift=-126-e;
if(shift>=26)frac=0;
else frac=jam8(frac,shift);
if((frac&127)==64){if(frac&128)frac+=64;}else frac+=63;
if(frac>0x3fffffff)exp=1;frac>>=7;
}else if(e>127){
exp=255;
frac=0;
}else{
exp=e+127;
if((frac&127)==64){if(frac&128)frac+=64;}else frac+=63;
if((s32)frac<0){frac>>=1;exp++;}
frac>>=7;
}
}
out.b.frac=frac;out.b.exp=exp;out.b.sign=sign;
return out.f;
}
