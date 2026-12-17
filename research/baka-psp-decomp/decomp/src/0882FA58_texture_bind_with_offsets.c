extern s32 D_0895A430,D_0895A434;
typedef struct {s32 offset;u8 pad[16];s32 palette;u16 has_palette;u8 pad1a[6];s32 flags;} Texture;
extern void texture_bind_resolved(Texture*,s32,s32,s32,s32);
void texture_bind_with_offsets(Texture*a,s32 b,s32 c){u16 has=a->has_palette;u32 pal=0;s32 flags=a->flags;u32 data=a->offset;if(has){pal=a->palette;if(flags&2)pal+=D_0895A430;else pal+=D_0895A434;}if(flags&1){s32 base=D_0895A430+0xc000;data=data+base;}else data+=D_0895A434;texture_bind_resolved(a,data,pal,b,c);}