extern void adx_report_error(s32);
s32 adxt_lsc_error_callback(s32 a,s32 b){adx_report_error(b);}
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

s8 *libc_reverse_cstring(s8 *arg0) {
    s32 var_5;
    s32 var_6;
    s32 var_7;
    s32 var_7_2;
    s8 *temp_8;
    s8 *temp_9;
    s8 temp_10;
    s8 temp_11;

    var_7 = 0;
    if (*arg0 != 0) {
        do {
            var_7 += 1;
        } while (*(var_7 + arg0) != 0);
    }
    var_5 = var_7 - 1;
    var_6 = 0;
    var_7_2 = var_5;
    if (var_7_2 > 0) {
        do {
            temp_8 = var_6 + arg0;
            temp_9 = var_5 + arg0;
            temp_10 = *temp_8;
            temp_11 = *temp_9;
            var_5 = var_7_2 - 1;
            *temp_8 = temp_11;
            var_6 += 1;
            var_7_2 = var_5;
            *temp_9 = temp_10;
        } while (var_6 < var_7_2);
    }
    return arg0;
}

extern s8 D_0895C6E8[];
void libc_itoa_base(s32 n,s8 *out,u32 base){
s32 neg=n<0;u32 v=n;s32 i=0;
if(neg){if(base==10)v=-n;}
do{out[i++]=D_0895C6E8[v%base];v=v/base;}while(v);
if(neg)out[i++]='-';
out[i]=0;libc_reverse_cstring(out);
}
s32 libc_round_decimal_digits(s8 *p,s32 n){
s32 j=n-1,k;s8 *a,*b,c;
if(n>0){k=j;if(p[j]>=0x35){
again:a=p+j;j=k-1;*a=0x30;b=p+j;k=j;c=*b;
if(j>0){if(c==0x39)goto again;}
if(c!=0x39){*b=c+1;return 1;}return 0;
}}return 1;
}