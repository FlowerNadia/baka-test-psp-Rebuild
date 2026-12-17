typedef struct {u16 v[24];} Image;
typedef struct {s32 x,flags,y;Image *image,*palette;void *a,*b;u16 stride,palSize;f32 u,v,scaleU,scaleV;u8 pad[0x24];Image **parts;s32 count,x5c,mode;} Texture;
extern void gim_texture_select_clut_field(Texture*,s32);
void gim_texture_refresh_layout(Texture *p){
 Image *im=p->image;
 p->flags=0;
 if(im){
 s32 w,h,pw,ph,align;
 if(im->v[21]>=2)p->flags=1;
 if(im->v[23]>=2)p->flags|=2;
 w=im->v[4];h=im->v[5];
 pw=1<<(32-__builtin_allegrex_clz(w-1));
 ph=1<<(32-__builtin_allegrex_clz(h-1));
 if((w!=pw)|(h!=ph)){
 p->u=0;p->flags|=0x60;p->v=0;
 p->scaleU=(f32)w/pw;
 p->scaleV=(f32)h/ph;
 }
 align=(im->v[7]*8)/(s32)im->v[6]-1;
 p->stride=(w+align)&~align;
 }
 {Image *pal=p->palette;
 if(pal){
 s32 n;
 u32 count=pal->v[21];
 if(count>=2)p->flags|=4;
 if(pal->v[23]>=2)p->flags|=8;
 n=(pal->v[4]>>4)*count;
 if(pal->v[2]==3)n*=2;
 p->palSize=n<32?n:32;
 }
 }
 if(p->flags&10)p->flags|=16;
 else {
 s32 i;
 for(i=0;i<p->count;i++){
 if(p->parts[i]->v[7]){p->flags|=16;break;}
 }
 }
 gim_texture_select_clut_field(p,p->mode);
}