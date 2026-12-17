extern s32 gim_texture_load_picture(void*,void*);
extern s32 image_load_bmp(void*,u32*,s32,s32);
extern s32 image_load_tga(void*,u32*,s32,s32);
extern s32 image_load_tim2_picture(void*,u32*,s32,s32);
extern s32 gim_check_header(u32*,s32);
extern void *gim_get_picture(u32*,s32,s32);
s32 gim_texture_load_buffer(void*out,u32*data,s32 size,s32 mode){s32 r=0;if(!out)return 0;if(!data)return 0;if((u32)(size-1)<3U)return 0;{u32 magic=*data;if(magic==0x2e47494d){void*p;if(!gim_check_header(data,size))return 0;p=gim_get_picture(data,size,mode);if(!p)return 0;r=gim_texture_load_picture(out,p);}else if(magic==0x324d4954)r=image_load_tim2_picture(out,data,size,mode);else if((magic&0xffff)==0x4d42)r=image_load_bmp(out,data,size,mode);else r=image_load_tga(out,data,size,mode);}return r;}