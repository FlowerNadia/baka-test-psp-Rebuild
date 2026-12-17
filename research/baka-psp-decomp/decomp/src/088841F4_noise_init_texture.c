typedef struct {u8 pad[0x400];u8 *buf;u32 size;void *src;s32 type;u16 w,h,w2,h2;} Image;
typedef struct {u32 size,size2;u16 h,h2;void *buf;u8 pad[12];u16 w,hh;s32 type;} Work;
extern Work noise_texture_descriptor;
extern void *(*game_heap_api[])(u32,s32);
extern s32 (*scene_api[])(void);
extern s32 (*D_0893C00C[])(s32);
extern void memset(void*,s32,s32);
extern void noise_randomize_palette(Image*,s32);
void noise_init_texture(Image*p,void*src,u16 w,u16 h,s32 type){
u32 size,i;
memset(p,0,0x41c);
size=w*h;
p->w=w;p->h=h;p->w2=w;p->h2=h;
p->size=size;p->src=src;p->type=type;
noise_texture_descriptor.size=size;noise_texture_descriptor.size2=size;
noise_texture_descriptor.h2=h;noise_texture_descriptor.h=h;
noise_texture_descriptor.buf=src;noise_texture_descriptor.type=type;noise_texture_descriptor.w=w;noise_texture_descriptor.hh=h;
p->buf=game_heap_api[1](p->size,1);
D_0893C00C[5](scene_api[12]());
i=0;while(i<p->size){p->buf[i]=D_0893C00C[6](255);i++;}
noise_texture_descriptor.buf=p->buf;
noise_randomize_palette(p,2);
}