extern void memset(void*,s32,s32);extern s32 label_copy_glyphs(s32,u16*,s32,s32);
typedef struct{void*pad;void(*draw)(u16,void*,void*,s32,s32);}DrawTable5;
extern DrawTable5 font_dispatch;extern void*font18_bitmap_base;
typedef struct{char pad[16];u16 width;char pad2[12];u16 height;}Dim5;
s32 label_rasterize_twenty_one(s32 a,char*out,u8 b,Dim5*d){u16 ids[21];s32 result,i; memset(out,0,((d->width*d->height)>>1)&65535);result=label_copy_glyphs(a,ids,21,0);for(i=0;i<21;i++){if(ids[i]==65535)break;font_dispatch.draw(ids[i],font18_bitmap_base,out+i*9,b,512);}return result;}