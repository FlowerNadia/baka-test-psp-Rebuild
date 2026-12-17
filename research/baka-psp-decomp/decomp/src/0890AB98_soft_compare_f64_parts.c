typedef struct NumAB {u32 cls; s32 sign,exp,pad; u64 frac;} NumAB;
s32 soft_compare_f64_parts(NumAB *a,NumAB *b){
 if(a->cls<2 || b->cls<2)return 1;
 if((a->cls^4)==0 && (b->cls^4)==0)return b->sign-a->sign;
 if((a->cls^4)==0)return a->sign ? -1:1;
 if((b->cls^4)==0)return b->sign ? 1:-1;
 if((a->cls^2)==0 && (b->cls^2)==0)return 0;
 if((a->cls^2)==0)return b->sign ? 1:-1;
 if((b->cls^2)==0)return a->sign ? -1:1;
 if(a->sign!=b->sign)return a->sign ? -1:1;
 if(a->exp>b->exp)return a->sign ? -1:1;
 if(a->exp<b->exp)return a->sign ? 1:-1;
 if(a->frac>b->frac)return a->sign ? -1:1;
 if(a->frac<b->frac)return a->sign ? 1:-1;
 return 0;
}