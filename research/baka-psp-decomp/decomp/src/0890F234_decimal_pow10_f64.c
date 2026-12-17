extern volatile s32 D_08AE9C50;
extern char D_08AE9C00[];
typedef struct {s32 a,b;volatile u32 *commands;} Gu;
extern Gu *D_08AE9C88;
void sceGeBreak(s32,void*);
s32 gu_update_list_stall(void);
s32 gu_signal_call_list(u32 a){
u32 hi=__builtin_allegrex_ext(a,16,12)|0x110000;
volatile u32 *p=D_08AE9C88->commands,*q=p+1;
*p=hi|0x0E000000;D_08AE9C88->commands=q+1;*q=(a&0xffff)|0x0C000000;
{ s32 r=gu_update_list_stall();return r<0?r:0;}
}

extern double D_08956460, D_08956468, D_08956338[];
extern double __muldf3(double,double);
double decimal_pow10_f64(s32 n){double v=D_08956460;if(n<24)return D_08956338[n];if(n>0){double ten=D_08956468;do{v=__muldf3(v,ten);n--;}while(n>0);}return v;}
typedef union {double d; struct{u32 lo; s32 hi;} w;} DoubleBits;
double decimal_double_ulp(double x){DoubleBits in,out;s32 e,n,k;in.d=x;e=(in.w.hi&0x7ff00000)-0x03400000;if(e>0){out.w.hi=e;out.w.lo=0;return out.d;}n=-e>>20;k=n-20;if(n<20){out.w.hi=0x80000>>n;out.w.lo=0;return out.d;}out.w.hi=0;out.w.lo=k<31?1<<(31-k):1;return out.d;}
/* m2c draft; pspsnc-1.2.7503 -O2 -G0. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 decimal_bigint_compare(void *arg0, void *arg1) {
    s32 temp_2;
    s32 temp_4;
    s32 temp_6;
    s32 var_2;
    u32 *var_4;
    u32 *var_5;
    void *temp_6_2;

    temp_6 = M2C_FIELD(arg1, s32 *, 0x10);
    temp_2 = M2C_FIELD(arg0, s32 *, 0x10) - temp_6;
    if (temp_2 == 0) {
        temp_6_2 = arg0 + 0x14;
        temp_4 = temp_6 * 4;
        var_5 = (temp_6_2 + temp_4) - 4;
        var_4 = (arg1 + 0x14 + temp_4) - 4;
loop_3:
        if (*var_5 != *var_4) {
            var_2 = 1;
            if ((u32) *var_5 < (u32) *var_4) {
                var_2 = -1;
            }
            return var_2;
        }
        if ((u32) temp_6_2 < (u32) var_5) {
            var_5--;
            var_4--;
            goto loop_3;
        }
        return 0;
    }
    return temp_2;
}
