static __attribute__((always_inline)) inline s32 alpha(s32 v){v=(v*255)/128;if(v>255)v=255;return v;}
void texture_copy_convert_rows(u8 *arg0,u8 *arg1,s32 width,s32 height,s32 format){
s32 stride,n,a,positive;u8 first;u8 *out,*dst=arg0,*src=arg1;
switch(format){
case 0:return;
case 1:{s32 stride1,n1;u8 *out1;stride1=(width*2+15);stride1=(stride1 & ~15);if(height>0){positive=width>0;do{out1=dst;if(positive){n1=width;do{out1[0]=src[0];out1[1]=src[1];src+=2;out1+=2;}while(--n1);}dst+=stride1;}while(--height);}return;}
case 2:{s32 stride2,n2;u8 *out2;stride2=(width*4+15);stride2=(stride2 & ~15);if(height>0){positive=width>0;do{out2=dst;if(positive){s8 opaque=-1;n2=width;do{out2[0]=src[0];out2[1]=src[1];out2[2]=src[2];out2[3]=opaque;src+=3;out2+=4;}while(--n2);}dst+=stride2;}while(--height);}return;}
case 3:{s32 stride3,n3;u8 *out3;stride3=(width*4+15);stride3=(stride3 & ~15);if(height>0){positive=width>0;do{out3=dst;if(positive){n3=width;do{first=src[0];a=src[3];out3[0]=first;a=alpha(a);out3[1]=src[1];out3[2]=src[2];out3[3]=a;src+=4;out3+=4;}while(--n3);}dst+=stride3;}while(--height);}return;}
case 4:{s32 stride4,n4;u8 *out4;width=(width+1)/2;stride4=(width+15);stride4=(stride4 & ~15);if(height>0){positive=width>0;do{out4=dst;if(positive){n4=width;do{*out4++=*src++;}while(--n4);}dst+=stride4;}while(--height);}return;}
case 5:{s32 stride5,n5;u8 *out5;stride5=(width+15);stride5=(stride5 & ~15);if(height>0){positive=width>0;do{out5=dst;if(positive){n5=width;do{*out5++=*src++;}while(--n5);}dst+=stride5;}while(--height);}break;}
default:return;}}