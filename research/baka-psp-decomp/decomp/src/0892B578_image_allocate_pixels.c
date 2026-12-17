extern s32 image_allocate_pixels_ex(s32,s32,s32,s32,s32,s32,s32,s32);
s32 image_allocate_pixels(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g){return image_allocate_pixels_ex(a,b,0,c,d,e,f,g);}