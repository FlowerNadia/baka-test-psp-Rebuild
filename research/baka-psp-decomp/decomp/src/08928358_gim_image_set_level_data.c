typedef struct {char pad[24];s32 offset;char pad1[14];u16 width;u16 pad2;u16 height;} Grid;
typedef struct {s32 pad[3];Grid *a,*b;} Obj;
s32 gim_image_get_level_data(Obj*a,s32 x,s32 y){s32 r=0;if(a){Grid*g=a->a;if(g){u16 w=g->width,h=g->height;if(((x<0)|(x>=(s32)w))==0){s32 t=y%(s32)h;if(t<0)t+=h;r=((s32*)((char*)g+g->offset))[w*t+x];}}}return r;}
s32 grid_b_get_wrapped(Obj*a,s32 x,s32 y){s32 r=0;if(a){Grid*g=a->b;if(g){u16 w=g->width,h=g->height;if(((x<0)|(x>=(s32)w))==0){s32 t=y%(s32)h;if(t<0)t+=h;r=((s32*)((char*)g+g->offset))[w*t+x];}}}return r;}
void gim_image_set_level_data(Obj*a,s32 x,s32 y,s32 v){if(a){if(!v)return;Grid*g=a->a;if(g){u16 w=g->width,h=g->height;if(((x<0)|(x>=(s32)w))==0){s32 t=y%(s32)h;if(t<0)t+=h;((s32*)((char*)g+g->offset))[w*t+x]=v;}}}}