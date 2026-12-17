extern f32 trig_cosine_table[],trig_sine_table[];
f32 trig_cos_u8(u8 a){return trig_cosine_table[a&255];}
extern f32 math_cos_f32(f32),math_sin_f32(f32);
void trig_init_byte_angle_tables(void){f32 *q,*p;f32 t;s32 i;i=0;p=trig_sine_table;q=trig_cosine_table;do{t=(f32)i*3.1415927f*2.0f*0.00390625f;*p=math_sin_f32(t);*q=math_cos_f32(t);i++;p++;q++;}while(i<256);}
extern u32 crc16_table_1021[];
u16 crc16_compute_1021_complemented(u8*p,s32 n){u32 c=65535;while(--n>=0){u32 t=crc16_table_1021[((c>>8)&255)^*p++];c=(c<<8)^t;}return ~c&65535;}
s32 approach_s16_eighth(s16 a,s16*p,s8 step){s16 old=*p; s16 d=(a-old)>>3;if(step>0 && d<step)d=step;else if(step<0 && d>step)d=step;*p=old+d;if((step>0&&*p>=a)||(step<0&&*p<=a)){*p=a;return 1;}return 0;}