typedef struct{u8 pad[24];s8 mode;} Curve;
extern const s32 D_0894F9C8;extern const f32 D_08956FEC,D_08956FF0,D_08956FF4,D_08956FF8,D_08956FFC,D_08957000;
extern u64 D_08957020,D_08957028;
extern u64 soft_extend_f32_to_f64(f32),__floatsidf(s32),math_pow_checked_f64(u64,u64),math_asin_checked_f64(u64),math_acos_checked_f64(u64),math_log10_checked_f64(u64);
extern f32 soft_truncate_f64_to_f32(u64);
s32 acsfdr_volume_to_position(Curve *obj,s32 input){
volatile f32 value,temp; s32 result=0x316938;
if(input!=0){result=0;if(input!=-960){
switch(obj->mode){
default:case 0:value=soft_truncate_f64_to_f32(math_pow_checked_f64(D_08957020,soft_extend_f32_to_f64((f32)input*D_08956FEC)))*D_08956FF0;break;
case 1:{s32 n=input+960;s32 scale=D_0894F9C8;value=(f32)n*(f32)scale*D_08956FF4;}break;
case 2:value=soft_truncate_f64_to_f32(math_pow_checked_f64(D_08957020,soft_extend_f32_to_f64((f32)input*D_08956FEC)))*D_08956FF0;value=soft_truncate_f64_to_f32(math_asin_checked_f64(soft_extend_f32_to_f64(value*D_08956FF8)))*D_08956FFC;break;
case 3:value=soft_truncate_f64_to_f32(math_pow_checked_f64(D_08957020,soft_extend_f32_to_f64((f32)input*D_08956FEC)))*D_08956FF0;value=soft_truncate_f64_to_f32(math_acos_checked_f64(soft_extend_f32_to_f64(D_08957000-value*D_08956FF8)))*D_08956FFC;break;
case 4:temp=soft_truncate_f64_to_f32(math_log10_checked_f64(D_08957028));value=soft_truncate_f64_to_f32(math_log10_checked_f64(__floatsidf(-input)));value=(f32)D_0894F9C8*value/temp;break;
}
{f32 v=value;f32 cap;if(!(v>=0.0f))v=0.0f;value=v;cap=D_08956FF0;v=value;if(!(v<=cap))v=cap;value=v;}
result=(s32)value;
}}return result;
}