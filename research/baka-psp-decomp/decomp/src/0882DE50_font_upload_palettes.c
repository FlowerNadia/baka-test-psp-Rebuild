extern void font_blit_glyph(u16,s32,s32,s32,s16,s32,s32);
extern u32 font_palette_primary[16], font_palette_secondary[16];
extern void *sceGeEdramGetAddr(void);
extern void libc_copy_bytes(void *,const void *,s32);
extern void sceKernelDcacheWritebackInvalidateRange(void *,s32);
void font_blit_glyph18_2bpp(s32 a,s32 b,s32 c,s32 d,s32 e){font_blit_glyph(a&65535,b,c,d,(s16)e,18,0);}
s32 font_palette_rgb(s32 a){a&=255;if(a<16)return font_palette_primary[a]&0xffffff;return 0;}
s32 font_color_group_rgb(s32 a){a&=255;if(a<5)return font_palette_primary[a*3+1]&0xffffff;return 0;}
void font_upload_palettes(void){void *p; p=(u8*)sceGeEdramGetAddr()+0x154000;libc_copy_bytes(p,font_palette_primary,64);sceKernelDcacheWritebackInvalidateRange(p,64);p=(u8*)sceGeEdramGetAddr()+0x154040;libc_copy_bytes(p,font_palette_secondary,64);sceKernelDcacheWritebackInvalidateRange(p,64);}