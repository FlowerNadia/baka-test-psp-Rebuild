extern void *memset(void*,s32,u32);
void format_decimal_glyphs(u16 *out,u32 value,u8 padded,u8 digits){
 u8 buf[12];s32 first=0,seen=0;u32 divisor;s32 i,j,k;
 memset(buf,0,12);divisor=1;
 if(value && digits && digits<9){
 for(i=0;i<digits-1;i++)divisor*=10;
 for(i=0;i<digits;i++){
 buf[i]=value/divisor;
 if(!seen && buf[i]){first=(u8)i;seen=1;}
 value-=buf[i]*divisor;divisor/=10;
 }
 if(padded==1){
 i=0;k=0;for(;i<first;i++){out[i]=0;k++;}
 if(first<digits){out+=k;do{*out++=buf[first]+0x92;first++;}while(first<digits);}
 }else{
 for(;first<8;first++)*out++=buf[first]+0x92;
 }
 }else{
 if(padded==1){for(i=0;i<digits-1;i++)out[i]=0;out[digits-1]=0x92;}
 else *out=0x92;
 }
}