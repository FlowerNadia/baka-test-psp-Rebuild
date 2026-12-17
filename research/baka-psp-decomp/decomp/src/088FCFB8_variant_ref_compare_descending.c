typedef union {u8 ub;s8 sb;u16 uh;s16 sh;u32 uw;s32 sw;s64 wide;f32 f;f64 d;} VData;
typedef struct {u8 type;u8 pad[7];VData data;u8 tail[16];} Variant;
extern s32 D_08AE7BD0,D_08AE7BD4;
void cri_utf_get_value(s32,s32,s32,Variant*);
char *cri_utf_get_string(s32,s32,s32);
s32 libc_compare_cstrings(const char*,const char*);
s32 soft_compare_f64_nan_negative_alt(f64,f64);
s32 soft_compare_f64_nan_negative(f64,f64);
static __inline__ s32 cmp_ub(u8 x,u8 y){return x<y?1:x>y?-1:0;}
static __inline__ s32 cmp_sb(s8 x,s8 y){return x<y?1:x>y?-1:0;}
static __inline__ s32 cmp_uh(u16 x,u16 y){return x<y?1:x>y?-1:0;}
static __inline__ s32 cmp_sh(s16 x,s16 y){return x<y?1:x>y?-1:0;}
static __inline__ s32 cmp_uw(u32 x,u32 y){return x<y?1:x>y?-1:0;}
static __inline__ s32 cmp_sw(s32 x,s32 y){return x<y?1:x>y?-1:0;}
static __inline__ s32 cmp_wide(s64 *x,s64 *y){return *x<*y?1:*x>*y?-1:0;}
static __inline__ s32 cmp_float(f32 x,f32 y){s32 r=1;if(!(x>=y))goto out;r=-1;if(__builtin_expect(x>y,1))goto out;r=0;out:return r;}
static __inline__ s32 cmp_double(f64 x,f64 y){if(soft_compare_f64_nan_negative_alt(x,y)<0)return 1;return soft_compare_f64_nan_negative(x,y)>0?-1:0;}
s32 variant_ref_compare_descending(s32 *arg0,s32 *arg1){
 Variant a,b;s32 x=*arg0,y=*arg1; s32 ret;
 cri_utf_get_value(D_08AE7BD0,x,D_08AE7BD4,&a);
 cri_utf_get_value(D_08AE7BD0,y,D_08AE7BD4,&b);
 switch(a.type){
 case 0:ret=cmp_ub(a.data.ub,b.data.ub);break;
 case 1:ret=cmp_sb(a.data.sb,b.data.sb);break;
 case 2:ret=cmp_uh(a.data.uh,b.data.uh);break;
 case 3:ret=cmp_sh(a.data.sh,b.data.sh);break;
 case 4:ret=cmp_uw(a.data.uw,b.data.uw);break;
 case 5:ret=cmp_sw(a.data.sw,b.data.sw);break;
 case 6:case 7:ret=cmp_wide(&a.data.wide,&b.data.wide);break;
 case 8:ret=cmp_float(a.data.f,b.data.f);break;
 case 9:ret=cmp_double(a.data.d,b.data.d);break;
 case 10:{char *s=cri_utf_get_string(D_08AE7BD0,x,D_08AE7BD4);char*t=cri_utf_get_string(D_08AE7BD0,y,D_08AE7BD4);ret=libc_compare_cstrings(s,t);break;}
 default:ret=0;break;
 }
 return ret;
}