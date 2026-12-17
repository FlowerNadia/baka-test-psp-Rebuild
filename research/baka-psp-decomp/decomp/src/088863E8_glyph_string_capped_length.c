u16 glyph_string_capped_length(u16*p,u8 max){s32 n=0;while(*p!=0xffff){if(n<max)n++;p++;}return n;}
u16 label_copy_glyphs(u16*p,u16*out,u8 limit,u8 wrap){s32 total=0,n=0,stop=0;if(wrap){out[0]=0x39;n=1;limit++;}while(*p!=0xffff){if(n<limit){if(*p==0x29)stop=1;if(!stop){out[n]=*p;n++;}}p++;total++;}if(wrap){out[n]=0x3a;n++;}out[n]=0xffff;return total;}
extern void memset(void*,s32,s32),dialogue_parse_label(void*,u8,void*);
typedef struct Text {u8 pad[16];s32 size;void*data;} Text;
void dialogue_clear_and_render_label(void*a,u8 b,Text*c){memset(c->data,0,c->size);dialogue_parse_label(a,b,c);}
void text_wrap_cursor(u8*a,u8*b,u8 c,u8 d){if(c<*a){*b+=*a/c;*a%=c;(*a)--;if(d<*b)*b=0;}else if(*b>=d)*b=0;}