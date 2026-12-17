extern u8 *parse_aiff_header(u8*,u32*,s32*,s32*,u32*);
s32 aiff_read_stream_info(u8 *p,s32 size,s16 *used,s8 *flag,s8 *b,s8 *product,s8 *a,u32 *data,u32 *extra,s32 *ok){
u32 x=0;s32 y=0,z=0;u32 w=0;u8 *end;
if(size<4096){*used=0;return -1;}
end=parse_aiff_header(p,&x,&y,&z,&w);
if(!end)return -1;
*used=end-p;
if(*used<=0)return -1;
*data=x;*a=y;*b=z;*extra=w;*flag=-1;
*product=(*a * *b)/8;*ok=1;return 0;
}