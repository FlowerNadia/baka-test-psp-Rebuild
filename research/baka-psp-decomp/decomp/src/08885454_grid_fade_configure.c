extern u8 grid_fade_mesh[];extern void grid_fade_init_mesh(void*,u8,s32,u16,u8,u8);
void grid_fade_configure(u8 a,s32 b,u16 c,u8 d,u8 e){grid_fade_init_mesh(grid_fade_mesh,a,b,c,d,e);}
s32 grid_fade_step_quad(u16 a){s32 i=0;u16 sum=0;u8*base=grid_fade_mesh;u8*p=base+a*12;u8 step=base[3];do{u16 n=*(u16*)(p+0xa8);u8*q=base+n*16;u8 v=q[0x703];sum+=v;if(base[n+5]==0){s32 x=v-step;u8 z=0;if(x>=0)z=x;q[0x703]=z;base[n+5]=1;}i++;p+=2;}while(i<4);return sum==0;}
extern s32 sjis_to_utf8(void*,s32,void*);extern void libc_printf(char*,s32);extern char D_08947970[];
s32 sjis_to_utf8_checked(void*a,void*b,s32 c){s32 r=sjis_to_utf8(a,c*3+1,b);if(r<=0){libc_printf(D_08947970,r);return 0;}return 1;}
extern s32 glyph_index_to_sjis(u16);
s32 glyphs_to_sjis_pairs(u16*dst,u16*src,s32 count){s32 i=0;u16*p=src;for(;i<count;i++){s32 c=glyph_index_to_sjis(*p);if((u16)c==0xffff)return 0;*dst++=((c&0xff00)>>8)|((c&255)<<8);p++;}return 1;}
