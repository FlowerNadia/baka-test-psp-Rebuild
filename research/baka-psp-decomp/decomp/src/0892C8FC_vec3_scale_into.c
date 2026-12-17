extern s32 utf16_decode_advance(u32*);
extern void utf8_encode_advance(u8**,s32);
s32 utf16_to_utf8(u8*dst,u32 n,u32 a){u8 buf[16];u8*p;u32 left=n-1;u32 bytes;s32 ch,count=0;if(!n)return 0;while((ch=utf16_decode_advance(&a))!=0){p=buf;utf8_encode_advance(&p,ch);bytes=p-buf;if(left<bytes)break;left-=bytes;{s32 k=bytes-1;u8*q=buf;while(k!=-1){*dst++=*q++;k--;}}count++;}*dst=0;return count;}
s32 jis_check_character_code(u16 a){u32 c=a;u32 h,l;if((c<0x80)|((u32)(c-0xa0)<0x40))return 1;h=__builtin_allegrex_ext(c,8,7);l=c&0x7f;if(((u32)(h-0x21)>=0x5e)|(l<0x21))return 0;if(l>=0x7f)return 0;if(!(c>>15))return 1;if((h==0x22)|(h==0x26))return 0;if(h==0x27)return 0;if((u32)(h-0x29)<3)return 0;if((u32)(h-0x30)<0x3e)return 0;return 1;}
extern u16 *unicode_to_jis_table;
u16 unicode_to_jis_or_default(u32 a,u16 b){u16 v;if(a>0xffff||(v=unicode_to_jis_table[a])==0)v=b;return v;}
typedef union {f32 f;u32 u;} Bits;
void vec3_scale_into(u32*out,f32*in,f32 scale){Bits x,y,z;x.f=in[0]*scale;y.f=in[1]*scale;z.f=in[2]*scale;out[0]=x.u;out[1]=y.u;out[2]=z.u;}