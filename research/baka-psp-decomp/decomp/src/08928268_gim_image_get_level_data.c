typedef struct {char pad[24];s32 offset;char pad1[14];u16 width;u16 pad2;u16 height;} Grid;
typedef struct {s32 pad[3];Grid *a,*b;} Obj;
s32 gim_image_get_level_data(Obj*a,s32 x,s32 y){Grid*g;u16 w,h;if(!a)return 0;g=a->a;if(!g)return 0;w=g->width;h=g->height;if((x<0)|(x>=(s32)w))return 0;y%=h;if(y<0)y+=h;return ((s32*)((char*)g+g->offset))[w*y+x];}