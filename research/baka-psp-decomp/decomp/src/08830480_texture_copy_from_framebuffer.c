typedef struct {s32 offset;u16 stride;u8 pad[10];u16 width,height;u8 pad2[12];u32 flags;} Image;
extern s32 (*game_runtime_api[])(void);
extern u8 *D_0895A430,*D_0895A434;
extern s32 sceGeEdramGetAddr(void);
extern void sceGuCopyImage(s32,s16,s16,u16,u16,u16,s32,s32,s32,s32,s32);
extern void gu_texture_sync(void),gu_flush_texture_cache(void);
void texture_copy_from_framebuffer(Image*p,s16 x,s16 y){s32 base=sceGeEdramGetAddr();s32 dest=base+game_runtime_api[8]();s32 src=p->offset;if(p->flags&1)src+=(s32)(D_0895A430+0xc000);else src+=(s32)D_0895A434;{u16 w=p->width,h=p->height,stride=p->stride;sceGuCopyImage(3,x,y,w,h,stride,dest,0,0,stride,src);}gu_flush_texture_cache();gu_texture_sync();}