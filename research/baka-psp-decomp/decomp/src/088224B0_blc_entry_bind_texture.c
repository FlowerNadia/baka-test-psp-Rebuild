extern u8 blc_cache[]; extern u8 D_08972610[]; extern s32 D_08935768,D_0893576C;
extern void texture_bind_direct(void*,s32,s32);extern s32 blc_entry_busy(s32);extern void draw_textured_tile(void*,void*,s32,s32);
extern u8 D_08958B08[];
u8 blc_entry_get_frame(s32 a){a&=65535;return blc_cache[a*16+0xE2];}
void blc_entry_bind_texture(s32 a){a&=65535;texture_bind_direct(D_08972610+a*36,1,1);}
void blc_entry_reset_animation(s32 a){u8*p; a&=65535;p=blc_cache+a*16;p[0xDB]=0;*(s32*)(p+0xE4)=D_0893576C;*(s32*)(p+0xE0)=D_08935768;}
void blc_entry_draw_at(s32 a,s16 b,s16 c,s32 d,s32 e,u8 f,u8 g){a&=65535;if(!blc_entry_busy(a)){blc_entry_bind_texture(a);*(s16*)(D_08958B08+16)=b;*(s16*)(D_08958B08+18)=c;*(s16*)(D_08958B08+20)=d;*(s32*)(D_08958B08+12)=e;draw_textured_tile(D_08958B08+8,D_08958B08,f&255,g&255);}}