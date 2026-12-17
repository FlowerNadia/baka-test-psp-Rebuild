typedef struct {u32 kind,sign;s32 exponent;u64 fraction;} FP;
extern void __unpack_d(const void*,FP*);
extern f64 soft_pack_f64(const FP*);
extern const FP D_08955D58;
static __inline__ __attribute__((always_inline)) int fp_inf(FP *p){return p->kind==4;}
static __inline__ __attribute__((always_inline)) int fp_zero(FP *p){return p->kind==2;}
static __inline__ __attribute__((always_inline)) const FP *divide_parts(FP *a,FP *b){
u64 numerator,denominator,bit,quotient,shifted;
 if(a->kind<2)return a;
 if(b->kind<2){return b;}
 a->sign^=b->sign;
 if(fp_inf(a)||fp_zero(a)){if(a->kind==b->kind){return &D_08955D58;}return a;}
 if(fp_inf(b)){a->fraction=0;a->exponent=0;return a;}
 if(fp_zero(b)){a->kind=4;return a;}
 numerator=a->fraction;denominator=b->fraction;a->exponent-=b->exponent;
 if(numerator<denominator){numerator<<=1;a->exponent--;}
 bit=0x1000000000000000ULL;quotient=0;
 do{if(numerator>=denominator){numerator-=denominator;quotient|=bit;}bit>>=1;shifted=numerator<<1;numerator=shifted;}while(bit);
 if((quotient&255)==128){if(quotient&256)quotient+=128;else if(shifted)quotient+=128;}
 a->fraction=quotient;
return a;
}
f64 __divdf3(f64 first,f64 second){
FP a,b;union {f64 d;u64 bits;u32 words[4];} fa,fb;
fa.d=first;fb.d=second;
__unpack_d(&fa,&a);__unpack_d(&fb,&b);
return soft_pack_f64(divide_parts(&a,&b));
}