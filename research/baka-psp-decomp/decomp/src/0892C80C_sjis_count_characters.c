/* identical to utf16_count_codepoints (matched), with its names changed by decompdecomp */
extern s32 sjis_decode_jis_advance(u32*);
s32 sjis_count_characters(u32 a){s32 n=0;while(sjis_decode_jis_advance(&a))n++;return n;}
s32 jis_check_character_code(u16 a){u32 c=a;u32 h,l;if((c<0x80)|((u32)(c-0xa0)<0x40))return 1;h=__builtin_allegrex_ext(c,8,7);l=c&0x7f;if(((u32)(h-0x21)>=0x5e)|(l<0x21))return 0;if(l>=0x7f)return 0;if(!(c>>15))return 1;if((h==0x22)|(h==0x26))return 0;if(h==0x27)return 0;if((u32)(h-0x29)<3)return 0;if((u32)(h-0x30)<0x3e)return 0;return 1;}
extern u16 *unicode_to_jis_table;
u16 unicode_to_jis_or_default(u32 a,u16 b){u16 v;if(a>0xffff||(v=unicode_to_jis_table[a])==0)v=b;return v;}
s32 is_unicode_scalar_value(u32 a){s32 v=0;if(a<=0x10ffff)v=((u32)(a-0xd800)<0x800)==0;return v;}