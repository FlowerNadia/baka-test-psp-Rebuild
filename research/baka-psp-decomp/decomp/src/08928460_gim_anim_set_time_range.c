s32 gim_texture_is_animated(u32*p){s32 r=0;if(p)r=(p[1]>>4)&1;return r;}
void gim_anim_set_time_range(volatile f32*p,f32 a,f32 b){if(p){p[13]=b;p[12]=a;}}
void gim_anim_set_looping(u32*p,s32 a){if(p){if(!a){p[1]|=128;return;}p[1]&=~128u;}}
typedef struct {char pad[24];s32 offset;char pad1[14];u16 width;u16 pad2;u16 height;} Grid;
typedef struct {s32 pad[3];Grid *a,*b;} Obj;
void gim_palette_set_level_data(Obj*a,s32 x,s32 y,s32 v){if(a){if(!v)return;Grid*g=a->b;if(g){u16 w=g->width,h=g->height;if(((x<0)|(x>=(s32)w))==0){s32 t=y%(s32)h;if(t<0)t+=h;((s32*)((char*)g+g->offset))[w*t+x]=v;}}}}