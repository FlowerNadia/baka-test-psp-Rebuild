/* identical to soft_compare_f64_nan_negative (matched), with its names changed by decompdecomp */
extern s32 D_08AE9C84;s32 gu_get_all_status(void){return D_08AE9C84;}
typedef struct{u32 kind;u32 data[7];}FpParts;typedef union{f64 value;u32 data[4];}FpRaw;
void __unpack_d(const FpRaw*,FpParts*);s32 soft_compare_f64_parts(FpParts*,FpParts*);
s32 soft_compare_f64_nan_negative_alt(f64 a,f64 b){FpParts x,y;FpRaw aa,bb;s32 r;aa.value=a;bb.value=b;__unpack_d(&aa,&x);__unpack_d(&bb,&y);r=-1;if(x.kind>=2&&y.kind>=2)r=soft_compare_f64_parts(&x,&y);return r;}
s32 soft_compare_f64_nan_positive(f64 a,f64 b){FpParts x,y;s32 r;__unpack_d(&a,&x);__unpack_d(&b,&y);r=1;if(x.kind>=2&&y.kind>=2)r=soft_compare_f64_parts(&x,&y);return r;}
s32 __cmpdf2(f64 a,f64 b){FpParts x,y;FpRaw aa,bb;aa.value=a;bb.value=b;__unpack_d(&aa,&x);__unpack_d(&bb,&y);return soft_compare_f64_parts(&x,&y);}
