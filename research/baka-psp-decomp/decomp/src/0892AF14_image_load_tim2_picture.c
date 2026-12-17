typedef struct TexRec {s32 size,pad4,offset; s16 data,paletteSize; s8 pad10,levels;u8 flags;s8 format;s16 width,height;} TexRec;
extern s32 D_08957228[];
extern void gim_texture_clear_resources(void*);
extern s32 gim_image_get_level_data(void*,s32,s32);
extern s32 grid_b_get_wrapped(void*,s32,s32);
extern void texture_copy_convert_rows(s32,void*,s32,s32,s32);
extern void tim2_unswizzle_palette_256(s32,s32,s32);
extern s32 image_allocate_pixels(void*,s32,s32,s32,s32,s32,s32);
extern void image_allocate_palette(void*,s32,s32,s32,s32,s32);
extern void sceKernelDcacheWritebackAll(void);
static inline s32 valid_idx(u8*file,s32 index){ return index>=0 && index<*(s16*)(file+6); }
static inline __attribute__((always_inline)) s32 load_tex(void *object,u8*file,s32 index){
 TexRec *r; s32 i,w,h,kind;u8 *data,*mipInfo;
 if(object==0)return 0;
 gim_texture_clear_resources(object);
 if(!valid_idx(file,index))return 0;
 r=(TexRec*)(file+16);if(*(s8*)(file+5))r=(TexRec*)(file+128);
 if(index>0){s32 remaining=index;do{ remaining--;r=(TexRec*)((u8*)r+r->size);}while(remaining!=0);}
 if(r->levels){
  s32 fmt=D_08957228[r->format];
  w=r->width; h=r->height;
  if(!image_allocate_pixels(object,fmt,w,h,r->levels,1,0))return 0;
  mipInfo=r->levels>=2?(u8*)r+48:0;
  data=(u8*)r+r->data;
  for(i=0;i<r->levels;i++){
   s32 handle=gim_image_get_level_data(object,i,0);
   texture_copy_convert_rows(handle,data,w,h,r->format);
   if(mipInfo){w=(w+1)/2;h=(h+1)/2;data+=((s32*)(mipInfo+16))[i];}
  }
 }
 kind=r->flags&7;
 if(kind){
  s32 format=D_08957228[kind];
  s32 length=r->paletteSize;
  {u8 *paletteData=(u8*)r+r->data+r->offset;
  image_allocate_palette(object,format,length,1,1,0);
  {s32 handle=grid_b_get_wrapped(object,0,0);
  if(!handle)return 0;
  texture_copy_convert_rows(handle,paletteData,length,1,kind);
  if((s8)r->flags>=0)tim2_unswizzle_palette_256(handle,format,length);}}
 }
 sceKernelDcacheWritebackAll();return 1;
}
s32 image_load_tim2_picture(void *object,u8*file,s32 unused,s32 index){
 return load_tex(object,file,index);
}