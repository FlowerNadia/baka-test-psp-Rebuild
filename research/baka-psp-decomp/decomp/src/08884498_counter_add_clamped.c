extern u16 *font_extra_sjis_codes;
u16 glyph_to_extra_sjis(s32 a){s32 c=a&0xffff;u16 r=0xffff;if(c>=0xD80){c-=0xD80;r=*(font_extra_sjis_codes+c);}return r;}
u16 sjis_lookup_extra_glyph(s32 a){s32 c=a&0xffff;u16 result=0xffff;if(c>=0x9873){u16*p=font_extra_sjis_codes;s32 i=0;do{if(c==*p){result=i+0xD80;break;}i++;p++;}while(i<24);}return result;}
typedef struct {u8 pad[0x418];s16 value;} Counter;
s32 counter_sub_clamped(Counter*p,u8 a,s16 b){s32 t=p->value-a;p->value=t;if((s16)t<b){p->value=b;return 1;}return 0;}
s32 counter_add_clamped(Counter*p,u8 a,s16 b){s32 t=p->value+a;p->value=t;if((s16)t>b){p->value=b;return 1;}return 0;}