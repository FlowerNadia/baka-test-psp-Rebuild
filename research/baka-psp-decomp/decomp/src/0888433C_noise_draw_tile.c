typedef struct {u8 pad[0x410];u16 x,y,w,h;s16 f;u16 counter;} Anim;
typedef union {u8 b[48];u16 h[24];s32 w[12];} Block;
extern Block noise_texture_descriptor,noise_tile_parameters;
extern void noise_randomize_palette(Anim*,u8),texture_bind_direct(void*,s32,s32),draw_textured_tile(void*,void*,s32,s32);
void noise_draw_tile(Anim*a,u16 x,u16 y,s32 z,u16 limit,u8 mode){
if(mode){s32 n=a->counter+1;a->counter=n;if(limit<(n&65535)){noise_randomize_palette(a,mode);a->counter=0;}
noise_texture_descriptor.h[14]=a->x;noise_texture_descriptor.h[15]=a->y;noise_texture_descriptor.h[8]=a->x;noise_texture_descriptor.h[9]=a->y;
noise_tile_parameters.h[8]=x;noise_tile_parameters.h[9]=y;noise_tile_parameters.h[10]=z;noise_tile_parameters.b[15]=a->f;
noise_tile_parameters.h[0]=a->x;noise_tile_parameters.h[2]=a->w;noise_tile_parameters.h[1]=a->y;noise_tile_parameters.h[3]=a->h;
texture_bind_direct(noise_texture_descriptor.b+12,1,1);draw_textured_tile(noise_tile_parameters.b+8,&noise_tile_parameters,0,0);
}}