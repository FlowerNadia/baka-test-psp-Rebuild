typedef struct {u32 cls,sign;s32 exp;u32 pad;u64 frac;} FP;
typedef union {f64 d;u64 bits;u8 pad[16];} DB;
void __unpack_d(DB*,FP*);
f64 soft_pack_f64(FP*);
extern FP D_08955D58;
static __inline__ s32 fp_nan(FP*p){return p->cls<2;}
static __inline__ s32 fp_inf(FP*p){return p->cls==4;}
static __inline__ s32 fp_zero(FP*p){return p->cls==2;}
static __inline__ FP* with_sign(FP*x,FP*a,FP*b){x->sign=a->sign!=b->sign;return x;}

static __inline__ __attribute__((always_inline)) FP *mul_parts(FP*a,FP*b,FP*c){
 u64 low, high;
 if(fp_nan(a))return with_sign(a,a,b);
 if(fp_nan(b))return with_sign(b,a,b);
 if(fp_inf(a)){if(fp_zero(b))return &D_08955D58;return with_sign(a,a,b);}
 if(fp_inf(b)){if(fp_zero(a))return &D_08955D58;return with_sign(b,a,b);}
 if(fp_zero(a))return with_sign(a,a,b);
 if(fp_zero(b))return with_sign(b,a,b);
 {
  u32 nl = (u32)a->frac;
  u32 nh = (u32)(a->frac >> 32);
  u32 ml = (u32)b->frac;
  u32 mh = (u32)(b->frac >> 32);
  u64 pp_lh = (u64)ml * nh;
  u64 pp_hl = (u64)mh * nl;
  u64 pp_hh = (u64)mh * nh;
  u64 pp_ll = (u64)ml * nl;
  u64 res2 = 0;
  u64 res1;
  u64 ps = pp_hl + pp_lh;
  if(ps < pp_hl) res2 += 0x100000000ULL;
  pp_hl = (u64)(u32)ps << 32;
  res1 = pp_ll + pp_hl;
  if(res1 < pp_ll) res2++;
  high = res2 + ((ps >> 32) + pp_hh);
  low = res1;
 }
 c->exp = a->exp + b->exp + 4;
 c->sign = a->sign != b->sign;
 while(high > 0x1fffffffffffffffULL){
  u64 odd = high & 1ULL;
  high >>= 1;
  c->exp++;
  if((u32)odd){low >>= 1; low |= 0x8000000000000000ULL;}
 }
 while(high <= 0x0fffffffffffffffULL){
  high <<= 1;
  c->exp--;
  if(low & 0x8000000000000000ULL) high |= 1;
  low <<= 1;
 }
 if((high & 0xff) == 0x80){
  if(high & 0x100) high += 0x80;
  else if(low) high += 0x80;
 }
 c->frac = high;
 c->cls = 3;
 return c;
}

f64 __muldf3(f64 x,f64 y){
 FP a,b,c;DB xx,yy;xx.d=x;yy.d=y;
 __unpack_d(&xx,&a);__unpack_d(&yy,&b);
 return soft_pack_f64(mul_parts(&a,&b,&c));
}
