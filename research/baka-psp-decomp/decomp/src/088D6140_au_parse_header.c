static inline u32 rdle(const u8*p){return p[0]|p[1]<<8|p[2]<<16|p[3]<<24;}
static inline u32 swapu(u32 v){return (v>>24)|((v>>8)&0xff00)|((v<<8)&0xff0000)|(v<<24);}
static inline s32 swaps(s32 v){return ((u32)v>>24)|((v>>8)&0xff00)|((v<<8)&0xff0000)|(v<<24);}
void *au_parse_header(u8*p,s32 size,s32*rate,s32*channels,s32*bits,s32*count,s32*format){
 s32 magic=rdle(p); s32 offset,bytes,ch,n; u32 kind,rawkind,rawbytes; u8 *result;
 u32 first=magic^0x64732e;u32 second=magic^0x646e732e;if((first!=0)&(second!=0)){result=0;goto end;}
 offset=p[4]|p[5]<<8|p[6]<<16|p[7]<<24;offset=swapu(offset);if(size<offset){result=0;goto end;}
 bytes=p[8]|p[9]<<8|p[10]<<16|p[11]<<24;kind=p[12]|p[13]<<8|p[14]<<16|p[15]<<24;bytes=swapu(bytes);kind=swapu(kind);u8*q=p+16;
 switch(kind){case 1:*format=2;*bits=8;break;case 2:*format=1;*bits=8;break;case 3:*format=0;*bits=16;break;default:result=0;goto end;}

 *rate=swaps(rdle(q));q+=4;ch=swaps(rdle(q));*channels=ch;
 if(*format==2)*count=bytes/ch;
 else if(*format==1)*count=bytes/ch;
 else{n=0x7fff0000;if(*format==0)n=(bytes/2)/ch;*count=n;}
result=p+offset;
end:
 return result;
}
