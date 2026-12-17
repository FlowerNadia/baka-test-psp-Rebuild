/* identical to is_unicode_scalar_value (matched), with its names changed by decompdecomp */
s32 jis_check_character_code(s32 a){u32 c=a&0xffff;u32 h,l;if(((c<0x80)|((u32)(c-0xa0)<0x40))==0){h=__builtin_allegrex_ext(c,8,7);l=c&0x7f;if(((((u32)(h-0x21)>=0x5e)|(l<0x21))==0)&&(l<0x7f)){if(c>>15){if((((h==0x22)|(h==0x26))==0)&&(h!=0x27)&&((u32)(h-0x29)>=3)){if((u32)(h-0x30)>=0x3e)return 1;return 0;}return 0;}return 1;}return 0;}return 1;}
extern u16 *unicode_to_jis_table;
u32 unicode_to_jis_or_default(u32 a,u16 b){u32 v;if(a>0xffff||(v=unicode_to_jis_table[a])==0)v=b;return v;}
s32 is_unicode_scalar_value_alt(u32 a){s32 v=0;if(a<=0x10ffff){v=1;if((u32)(a-0xd800)<0x800)v=0;}return v;}