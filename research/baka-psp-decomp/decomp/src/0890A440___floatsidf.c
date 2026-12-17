typedef union { u64 ll; struct {u32 lo,hi;} w; } U_A440;
typedef struct { s32 kind; s32 sign; s32 exp; volatile U_A440 frac; } FP_A440;
extern f64 soft_pack_f64(FP_A440 *);
extern f64 D_08957288;
f64 __floatsidf(s32 a) {
 FP_A440 x; s32 e; U_A440 ret;
 x.kind=3; x.sign=(u32)a>>31;
 if(a==0) x.kind=2;
 else {
 x.exp=60;
 if(x.sign) {
 if((u32)a==0x80000000) return D_08957288;
 x.frac.ll=(s64)-a;
 } else x.frac.ll=(s64)a;
 e=x.exp;
 if(x.frac.w.hi<=0xfffffff) {
 for (;;) { u32 hi; x.frac.ll <<=1; hi=x.frac.w.hi; if (hi>0xfffffff) {--e; break;} --e; }
 x.exp=e;
 }
 }
 return soft_pack_f64(&x);
}
