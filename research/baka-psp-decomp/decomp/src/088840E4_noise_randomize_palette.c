typedef struct {u8 r,g,b,a;} Pixel;
typedef struct {char pad[0x18]; s32 (*random)(s32); char pad2[0x34]; s32 (*seed)(void);} Callbacks;
extern Callbacks D_0893C00C;
typedef struct {char pad[0x14];u16 format;char pad2[10];void *data;u16 stride;} Texture;
extern Texture noise_texture_descriptor;
void noise_randomize_palette(Pixel *arg0,u8 mode) {
s32 i; Pixel *p;
D_0893C00C.random(D_0893C00C.seed());
if(mode==1) {
i=0;p=arg0;
do {p->r=D_0893C00C.random(256);p->g=D_0893C00C.random(256);p->b=D_0893C00C.random(256);p->a=255;i++;p++;}while(i<256);
}else {i=0;p=arg0;do {s32 c=D_0893C00C.random(256);p->b=c;p->g=c;p->r=c;p->a=255;i++;p++;}while(i<256);}
noise_texture_descriptor.stride=32;noise_texture_descriptor.format=5;noise_texture_descriptor.data=arg0;
}