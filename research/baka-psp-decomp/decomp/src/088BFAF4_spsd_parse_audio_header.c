typedef struct {u8 pad[7];u8 a,mode,channels;u8 gap[2];s32 count;u8 tail[26];u16 field;} H;
s32 spsd_parse_audio_header(H*p,s32 unused,s16*out0,s8*out1,u8*out2,s8*out3,s8*out4,s32*out5,s32*out6,s32*out7,s16*out8){
*out0=p->a<<4;*out4=(p->channels&3)+1;*out5=p->field;
switch(p->mode){
case 0:*out2=16;*out3=*out4*2;*out7=1;*out6=p->count/2;*out8=0;break;
case 1:*out2=8;*out3=(u8)*out4;*out7=1;*out6=p->count;*out8=1;break;
case 2:case 3:*out2=4;*out3=(u8)*out4;*out7=2;*out6=p->count*2;*out8=2;break;
}
*out3=2;*out7=1;*out6=p->count/2;*out2=16;*out1=-1;return 0;
}