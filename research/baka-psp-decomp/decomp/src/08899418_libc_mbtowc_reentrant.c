typedef struct {u8 pad[0x34];char *encoding;} Encoding;
extern char D_08949B10[],D_08949B18[],D_08949B20[];
extern u32 D_0895CD30[12][9];extern s32 D_0895CB80[12][9];
extern s32 libc_cstring_length(const char*),libc_compare_cstrings(const char*,const char*);
u32 libc_mbtowc_reentrant(Encoding *ctx,s16 *out,u8 *src,u32 size,s32 *mode){
 s16 dummy;u8 *original=src;u32 n,action;u8 *start,*p,*next;s32 state,*statePtr;u8 c,b;
 if(out==NULL)out=&dummy;
 if(src!=NULL&&size==0)return -1;
 if(ctx->encoding==NULL)goto single;
 if(libc_cstring_length(ctx->encoding)<2)goto single;
 if(libc_compare_cstrings(ctx->encoding,D_08949B10)==0){
 c=original[0];if(src==NULL)return 0;
 if((c>=0x81&&c<0xA0)||(c>=0xE0&&c<0xF0)){
 b=original[1];if(size<2)return -1;
 if((b>=0x40&&b<0x7f)||(b>=0x80&&b<0xfd)){*out=(c<<8)+b;return 2;}return -1;
 }goto single;
 }
 if(libc_compare_cstrings(ctx->encoding,D_08949B18)==0){
 c=original[0];if(src==NULL)return 0;
 if(c>=0xA1&&c<0xFF){b=original[1];if(size>=2){if(b<0xA1||b>=0xFF)return -1;}else return -1;*out=(c<<8)+b;return 2;}
 goto single;
 }
 if(libc_compare_cstrings(ctx->encoding,D_08949B20)!=0)goto single;
 if(src==NULL){*mode=0;return 1;}
 state=3;if(*mode==0)state=0;n=0;start=original;
 if(n<size){do{
 s32 offset;c=original[n];offset=state*36;
 switch(c){
 case 0:offset+=24;action=*(u32*)(offset+(u32)D_0895CD30);statePtr=(s32*)(offset+(u32)D_0895CB80);break;
 case 0x1B:offset+=0;action=*(u32*)(offset+(u32)D_0895CD30);statePtr=(s32*)(offset+(u32)D_0895CB80);break;
 case 0x24:offset+=4;action=*(u32*)(offset+(u32)D_0895CD30);statePtr=(s32*)(offset+(u32)D_0895CB80);break;
 case 0x40:offset+=12;action=*(u32*)(offset+(u32)D_0895CD30);statePtr=(s32*)(offset+(u32)D_0895CB80);break;
 case 0x28:offset+=8;action=*(u32*)(offset+(u32)D_0895CD30);statePtr=(s32*)(offset+(u32)D_0895CB80);break;
 case 0x42:offset+=16;action=*(u32*)(offset+(u32)D_0895CD30);statePtr=(s32*)(offset+(u32)D_0895CB80);break;
 case 0x4A:offset+=20;action=*(u32*)(offset+(u32)D_0895CD30);statePtr=(s32*)(offset+(u32)D_0895CB80);break;
 default:{s32 col=8;if(c>=0x21&&c<0x7F)col=7;offset+=col*4;action=*(u32*)(offset+(u32)D_0895CD30);statePtr=(s32*)(offset+(u32)D_0895CB80);break;}
 }
 state=*statePtr;
 switch(action){
 case 5:goto advance;
 case 6:*mode=0;*out=0;return n;
 case 0:*mode=0;*out=start[0]&255;return n+1;
 case 1:*mode=0;*out=(start[0]<<8)+start[1];return n+1;
 case 2:*mode=1;*out=(start[0]<<8)+start[1];return start-original+2;
 case 3:case 4:start=original+n+1;goto advance;
 default:return -1;
 }
 advance:n++;}while(n<size);}return -1;
 single:if(src){*out=original[0]&255;return original[0]!=0;}return 0;
}
