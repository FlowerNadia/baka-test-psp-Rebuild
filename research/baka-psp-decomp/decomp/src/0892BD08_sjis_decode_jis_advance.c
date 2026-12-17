extern u16 jis_replacement_code;
u32 sjis_decode_jis_advance(u8** arg0){
 u8*p=*arg0;u32 c=*p++;s32 row,col,plane;u32 result;
 s32 single=((c>>7)^1)|((u32)((c+0x60)&255)<0x40);if(single)goto ascii;if(c>=0xFD)goto ascii;goto decode;ascii:result=c;end:*arg0=p;return result;decode:plane=0;row=0;col=0;
 if(((c+0x7F)&255)<0x1F)row=c*2-0x101;
 else if(((c+0x20)&255)<0x10)row=c*2-0x181;
 else if(((c+0x10)&255)<0xD){s32 doubled=c*2;row=doubled-0x1D9;if(c>=0xF4)row=doubled-0x19B;plane=1;}
 if(row){
 c=*p++;
 if(((c-0x40)&255)<0x3F)col=c-0x3F;
 else if(((c-0x80)&255)<0x1F)col=c-0x40;
 else if(((c+0x61)&255)<0x5E){col=c-0x9E;row++;}
 if(plane){if(row==7)row=1;else if(row==11)row=5;else if(row==77)row=15;}
 }
 if((row==0)|(col==0))result=jis_replacement_code;
 else result=((plane<<15)|((row+0x20)<<8)|(col+0x20))&0xFFFF;
 goto end;
}
