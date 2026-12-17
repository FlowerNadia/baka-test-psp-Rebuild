s32 jis_check_double_byte_code(u16 a){u32 x=a;u32 h=__builtin_allegrex_ext(x,8,7);u32 l=x&127;u32 top=x>>15;if((((u32)(h-33)>=94)|(l<33))||l>=127||(top!=0&&(((h==38)|(h==34))||h==39||(u32)(h-41)<3||(u32)(h-48)<62)))return 0;return 1;}
extern f64 soft_extend_f32_to_f64(f32);
extern f64 sqrt(f64);
extern f32 soft_truncate_f64_to_f32(f64);
f32 vec3_length(f32 *p){return soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(p[0]*p[0]+p[1]*p[1]+p[2]*p[2])));}
void vec3_normalize_in_place(f32 *p){f32 len=soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(p[0]*p[0]+p[1]*p[1]+p[2]*p[2])));f32 scale;if(len<=0.0f)scale=0.0f;else scale=1.0f/len;p[0]*=scale;p[1]*=scale;p[2]*=scale;}
extern u32 utf8_replacement_codepoint;
u32 utf8_decode_codepoint(u8 **arg0){u8 *p=*arg0;u32 c=*p++;u32 n;if((s8)c<0){n=64;if((u32)((c+62)&255)<51){c&=127;do{c=((c&(n-1))<<6)|(*p&63);n<<=5;p++;}while(c>=n);}else c=utf8_replacement_codepoint;}*arg0=p;return c;}