typedef struct {u8 a,b,c,d,e,f; s16 g,h,i,x,y;u8 z;} W;
extern void board_get_grid_bounds(u8*,u8*,u8*,u8*);
void board_minimap_init(W *p){u8 v[4];s32 x,y;
p->a=1;p->b=0;p->c=0;p->d=1;p->e=0;p->f=0;p->g=0;p->h=255;p->i=0;p->y=0;p->x=0;
board_get_grid_bounds(&v[1],&v[3],&v[0],&v[2]);
p->x-=v[1]*4;p->y-=v[3]*4;
p->x+=(112-(v[0]-v[1])*4)/2;p->y+=(80-(v[2]-v[3])*4)/2;p->z=0;}