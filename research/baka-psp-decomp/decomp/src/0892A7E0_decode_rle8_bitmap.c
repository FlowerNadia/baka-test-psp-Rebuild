extern void memset(void*,s32,s32);
void decode_rle8_bitmap(u8 *dst,u8 *src,s32 width,s32 height){
s32 stride=width+15;stride=__builtin_allegrex_ins(stride,0,0,4); s32 h=height;u8 *row=dst+stride*(height-1),*out; s32 total=stride*height; s32 x,y,n,run,k;u8 dx,dy;
if(height<0){row=dst;h=-height;stride=-stride;total=-total;}
memset(dst,0,total);x=0;y=0;out=row;
while(y<h){run=1;n=*src++;
if(n==0){n=*src++;if(n<3){if(n==1)return;if(n==0){row-=stride;out=row;y++;x=0;}else{dx=*src++;dy=*src++;x+=dx;y+=dy;row-=stride*dy;out=row+x;}continue;}run=0;}
n=width-x<n?width-x:n;
if(run){if(n>0){k=n;do{*out++=*src;--k;}while(k!=0);}src++;}
else{if(n>0){k=n;do{*out++=*src++;--k;}while(k!=0);}src+=n&1;}
x+=n;
}
}
