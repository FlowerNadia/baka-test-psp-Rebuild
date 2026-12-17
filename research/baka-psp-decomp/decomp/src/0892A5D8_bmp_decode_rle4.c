extern void *memset(void*,s32,s32);
void bmp_decode_rle4(u8 *dst,u8 *src,s32 width,s32 height) {
s32 stride=(width+1)/2+15; stride=__builtin_allegrex_ins(stride,0,0,4);
u8 *row=dst+stride*(height-1),*out; s32 size=stride*height,x,y;
if(height<0){row=dst;height=-height;stride=-stride;size=-size;}
memset(dst,0,size);
x=0;y=0;out=row;
while(y<height){
s32 run=1;size=*src++;
if(size==0){size=*src++;if(size<3){
if(size==1)return;
if(size==0){out=row-stride;row=out;y++;x=0;}
else {s32 dx=*src++,dy=*src++;x+=dx;y+=dy;row-=stride*dy;out=row+x/2;}
continue;
}run=0;}
size=width-x<size?width-x:size;
if(run){s32 i;for(i=0;i<size;i++,x++){s32 v=*src;if(!(i&1))v>>=4;v&=15;if(!(x&1))*out=v;else{*out|=v<<4;out++;}}src++;}
else {s32 i;for(i=0;i<size;i++,x++){s32 v=*src;if(!(i&1))v>>=4;else src++;v&=15;if(!(x&1))*out=v;else{*out|=v<<4;out++;}}{s32 t=size+1;t+=(u32)t>>31;src+=(size&1);src+=__builtin_allegrex_ext(t,1,1);}}
}
}