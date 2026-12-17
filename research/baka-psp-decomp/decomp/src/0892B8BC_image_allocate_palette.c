typedef struct ImageHeader {u16 size,refs,format,pad,width,one,bpp,align,one2,two,zero1,zero2;s32 headerBytes,dataOffset,total,reserved;u16 type,levels,planes,height;} ImageHeader;
typedef struct {u8 pad[16];ImageHeader *image;} ImageOwner;
extern s8 D_08957268[8];u32 gim_alloc_resource(s32);void gim_free_resource(void*);void gim_texture_refresh_layout(ImageOwner*);
s32 image_allocate_palette(ImageOwner *p,s32 format,s32 width,s32 levels,s32 height,u8 *external){
s32 count,bpp,stride,header,bytes,extra,i;u32 ha;ImageHeader *h,*old;u8 *data;u8 **out;
if(!p)return 0;
if((u32)(width-1)>=256)return 0;
if((u32)(levels-1)>=8)return 0;
if(height<=0)return 0;
bpp=D_08957268[format&7];count=levels*height;old=p->image;
stride=((bpp*width+7)/8+15)&~15;
header=((count*4+63)/16)*16;
extra=external?0:stride*height;
if(old && --old->refs==0)gim_free_resource(old);
bytes=header+extra;ha=gim_alloc_resource(bytes);p->image=(ImageHeader*)ha;
if(!ha)return 0;
h=(ImageHeader*)ha;
h->size=48;h->refs=1;h->format=format;h->pad=0;h->width=width;h->one=1;h->bpp=bpp;h->align=16;h->one2=1;h->two=2;h->zero1=0;h->zero2=0;h->headerBytes=48;h->dataOffset=header;h->total=bytes;h->reserved=0;h->type=2;h->levels=levels;h->planes=3;h->height=height;
out=(u8**)(h+1);
data=external?external:(u8*)h+header;
for(i=0;i<count;i++){*out++=data;data+=stride;}
gim_texture_refresh_layout(p);return 1;}