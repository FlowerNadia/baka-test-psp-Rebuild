extern u32 D_08962E88[];
static inline s32 take(u32 bits,s32 count,s32 n,u32*out){s32 c=count-n;*out=bits>>c;return c;}
s32 crilayla_expand_backwards(void*unused,u8*src,s32 srcSize,u8*dst,s32 dstSize){
 u8*end=dst+dstSize; s32 overlap=(dst<src)==0; u8*start=dst;
 u32 bits; s32 count; u32 val; s32 distance,length,part; u8*p; u8*stop;
 src+=srcSize; dst=end; bits=0; count=0;
 while(dst!=start){
  while(count<25){bits=(bits<<8)|*--src;count+=8;}
  if(!(bits&D_08962E88[count--])){
   if(overlap==1&&dst-1<src){dst=end;break;}
   count=take(bits,count,8,&val);
   *--dst=val;
  }else{
   count=take(bits,count,13,&val);distance=val&8191;
   count=take(bits,count,2,&val);part=val&3;
   length=0;
   if(part==3){
    count=take(bits,count,3,&val);part=val&7;length=3;
    if(part==7){
     count=take(bits,count,5,&val);part=val&31;length=10;
     if(part==31){
      bits=(bits<<8)|*--src;count+=8;count=take(bits,count,8,&val);part=val&255;length=41;
      if(part==255){
       length=296;
       for(;;){bits=(bits<<8)|*--src;count+=8;count=take(bits,count,8,&val);part=val&255;if(part!=255)break;length+=255;}
      }
     }
    }
   }
   length=length+part+3;
   if(overlap==1&&dst-length<src){dst=end;break;}
   p=dst+distance+3;
   switch(length){
   case 3:*--dst=*--p;*--dst=*--p;*--dst=*--p;break;
   case 4:*--dst=*--p;*--dst=*--p;*--dst=*--p;*--dst=*--p;break;
   case 5:*--dst=*--p;*--dst=*--p;*--dst=*--p;*--dst=*--p;*--dst=*--p;break;
   case 6:*--dst=*--p;*--dst=*--p;*--dst=*--p;*--dst=*--p;*--dst=*--p;*--dst=*--p;break;
   case 7:*--dst=*--p;*--dst=*--p;*--dst=*--p;*--dst=*--p;*--dst=*--p;*--dst=*--p;*--dst=*--p;break;
   default:stop=p-length;while(stop<p)*--dst=*--p;break;
   }
  }
 }
 return end-dst;
}