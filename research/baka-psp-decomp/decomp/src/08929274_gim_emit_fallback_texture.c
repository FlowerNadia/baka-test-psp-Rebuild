extern u32 D_08957120[];
static inline s32 log2_u32(u32 v){return 31-__builtin_allegrex_clz(v);}
s32 gim_emit_fallback_texture(void *unused,u8 **cur,u8 *end,s32 flags){
u8 *p=*cur;u8 *next=p+0x18;if((u32)end<(u32)next)return 0;
{ s32 h=log2_u32(1);u32 addr=(u32)D_08957120;
u32 hi=((addr>>24 &15)<<16)|0xA8000008;
u32 sz=(h<<8)|0xB8000000;u32 lo;
addr &=0xFFFFFF;lo=addr|0xA0000000;sz|=log2_u32(1);
((u32*)p)[0]=0xC2000000;((u32*)p)[1]=0xC3000000;((u32*)p)[2]=lo;((u32*)p)[3]=hi;((u32*)p)[4]=sz;((u32*)p)[5]=0xCB000000;*cur=next;}return 1;}