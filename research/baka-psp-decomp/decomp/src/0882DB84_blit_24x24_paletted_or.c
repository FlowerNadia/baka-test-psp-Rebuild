#define PIX(v,b) ((u16)(v) ? (v)+(b) : 0)
void blit_24x24_paletted_or(u16 *src,u16 *dst,s16 color,s16 stride,u8 mode){
 u8 *s=(u8*)src,*d=(u8*)dst; s32 x,y;u16 base,b1,b2,b3; s32 t;
 if(!mode){base=color*3;b1=base<<4;
 for(y=0;y<24;y++){for(x=0;x<6;x++){
 t=*s&3;*d |=PIX(t,base);
 *d |=PIX((((*s&12)<<2)&65535),b1);d++;
 *d |=PIX((((*s&48)>>4)&65535),base);
 *d |=PIX((((*s&192)>>2)&65535),b1);d++;s++;
 }d+=stride;}
 }else{base=color*5;b1=base<<4;b2=base<<8;b3=base<<12;
 for(y=0;y<24;y++){for(x=0;x<6;x++){
 t=*src&15;*dst |=PIX(t,base);
 *dst |= ((u16)(t=*src&240) ? t+b1 : 0);
 *dst |= ((u16)(t=*src&3840) ? t+b2 : 0);
 *dst |=PIX(*src&61440&65535,b3);
 dst++;src++;}dst+=stride;}
 }}