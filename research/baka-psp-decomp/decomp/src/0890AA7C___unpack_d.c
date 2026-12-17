typedef enum{CLASS_SNAN,CLASS_QNAN,CLASS_ZERO,CLASS_NUMBER,CLASS_INFINITY} fpclass8;
typedef union {f64 value;u64 raw;struct{u64 fraction:52;u32 exp:11;u32 sign:1;}bits;} Dbits8;
typedef struct{fpclass8 kind;u32 sign;s32 exp;union{u64 ll;}fraction;} FP8;
void __unpack_d(Dbits8*src,FP8*dst){
u64 fraction=src->bits.fraction;
u32 exp=src->bits.exp;
u32 sign=src->bits.sign;
dst->sign=sign;
if(exp==0){
 if(fraction==0)dst->kind=CLASS_ZERO;
 else{dst->exp=-1022;dst->kind=CLASS_NUMBER;fraction<<=8;
 while(fraction<0x1000000000000000ULL){fraction<<=1;dst->exp--;}
 dst->fraction.ll=fraction;}
}else if(exp==2047){
 if(fraction==0)dst->kind=CLASS_INFINITY;
 else{if(fraction&((u64)0x80000 << 32))dst->kind=CLASS_QNAN;else dst->kind=CLASS_SNAN;
 dst->fraction.ll=fraction;}
}else{
 dst->exp=exp-1023;dst->kind=CLASS_NUMBER;dst->fraction.ll=(fraction<<8)|((u64)0x10000000 << 32);
}
}