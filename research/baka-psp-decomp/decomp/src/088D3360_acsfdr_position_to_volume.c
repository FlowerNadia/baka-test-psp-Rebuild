typedef struct {u8 pad[24];s8 mode;} Curve3360;
extern const s32 D_0894F9C8;
extern const f32 D_08956FDC,D_08956FE0,D_08956FE4,D_08956FE8;
extern f64 D_08957008,D_08957010,D_08957018;
f64 soft_extend_f32_to_f64(f32);f64 math_log10_checked_f64(f64);f64 __muldf3(f64,f64);f32 soft_truncate_f64_to_f32(f64);
f64 math_sin_f64(f64);f64 math_cos_f64(f64);f64 math_pow_checked_f64(f64,f64);
s32 acsfdr_position_to_volume(Curve3360 *p,s32 t){
 s32 result=-960;volatile f32 value,tmp,logbase;f32 clamp;
 if(t){
 result=0;
 if(t!=0x316938){
 switch(p->mode){
 case 0:
 default:
 value=soft_truncate_f64_to_f32(__muldf3(math_log10_checked_f64(soft_extend_f32_to_f64((f32)t/(f32)D_0894F9C8)),D_08957008));
 break;
 case 1:
 value=(f32)t/(f32)D_0894F9C8*D_08956FE0+D_08956FE4;
 break;
 case 2:
 tmp=soft_truncate_f64_to_f32(math_sin_f64(soft_extend_f32_to_f64((f32)t*D_08956FE8*(D_08956FDC/(f32)D_0894F9C8))))*(f32)D_0894F9C8;
 value=soft_truncate_f64_to_f32(__muldf3(math_log10_checked_f64(soft_extend_f32_to_f64(tmp*(D_08956FDC/(f32)D_0894F9C8))),D_08957008));
 break;
 case 3:
 tmp=(D_08956FDC-soft_truncate_f64_to_f32(math_cos_f64(soft_extend_f32_to_f64((f32)t*D_08956FE8*(D_08956FDC/(f32)D_0894F9C8)))))*(f32)D_0894F9C8;
 value=soft_truncate_f64_to_f32(__muldf3(math_log10_checked_f64(soft_extend_f32_to_f64(tmp*(D_08956FDC/(f32)D_0894F9C8))),D_08957008));
 break;
 case 4:
 logbase=soft_truncate_f64_to_f32(math_log10_checked_f64(D_08957010));
 {
  f32 scale=(f32)(*(volatile const s32 *)&D_0894F9C8);
  value=logbase*(f32)(0x316938-t)/scale;
 }
 value=-soft_truncate_f64_to_f32(math_pow_checked_f64(D_08957018,soft_extend_f32_to_f64(value)));
 break;
 }
 clamp=value;if(!(D_08956FE4<=clamp))clamp=D_08956FE4;value=clamp;
 clamp=value;if(!(clamp<=0.0f))clamp=0.0f;value=clamp;
 result=(s32)value;
 }
 }
 return result;
}
