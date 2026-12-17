typedef struct Params868 {u8 pad[16];u16 width;u8 pad2[12];u16 height;} Params868;
extern s32 label_copy_glyphs(s32,u16*,s32,s32);
extern void memset(void*,s32,s32);
extern s32 font18_bitmap_base;
extern struct {s32 a;void (*draw)(u16,s32,void*,s32,s32);}font_dispatch;
s32 label_rasterize_seven(s32 a,u8*dst,u8 c,Params868*p){
u16 ids[8];s32 r,i;u16*q;
memset(dst,0,((s32)(p->width*p->height)>>1)&65535);
r=label_copy_glyphs(a,ids,7,0);
i=0;
do{u16 id=ids[i];if(id==65535)break;font_dispatch.draw(id,font18_bitmap_base,dst+i*9,c,512);i++;}while(i<7);
return r;}