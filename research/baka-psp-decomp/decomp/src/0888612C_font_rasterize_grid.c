typedef struct{void *p[2];void (*draw)(u16,s32,s32,u8,s16,u8,u8);} Draw861;
extern Draw861 font_dispatch;
void font_rasterize_grid(u16 *p,u16 width,u8 kind,s32 base,s32 x,u8 scale,u8 mode){
u16 col=0,row=0;
if(base){while(*p!=65535){if(*p==65534){p++;row++;col=0;}else{u16 c=*p++;font_dispatch.draw(c,x,base+(((row*width+col)*scale)>>1),kind,(s16)width,scale,mode);col++;}}}
}