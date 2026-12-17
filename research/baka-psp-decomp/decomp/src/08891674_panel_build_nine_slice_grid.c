typedef struct {s16 x,y;} Point;
typedef struct {s32 a,b,c;u16 w,h;u8 pad[16];Point *points;} Panel;
void panel_build_nine_slice_grid(Panel *a,s16 x,s16 y,s32 w,s32 h){
s32 left=(s16)a->w;Point*p=a->points;s32 top=(s16)a->h;
s32 x1,x2,x3,y1,y2,y3;
p->x=x;p->y=y;p++;
x1=x+left;p->x=x1;p->y=y;
p++;x3=x+w;x2=x3-left;p->x=x2;p->y=y;p++;
p->x=x3;p->y=y;p++;
y1=y+top;p->x=x;p->y=y1;p++;
p->x=x1;p->y=y1;p++;p->x=x2;p->y=y1;p++;p->x=x3;p->y=y1;p++;
p->x=x;y3=y+h;y2=y3-top;p->y=y2;p++;p->x=x1;p->y=y2;p++;p->x=x2;p->y=y2;p++;p->x=x3;p->y=y2;p++;
p->x=x;p->y=y3;p++;p->x=x1;p->y=y3;p++;p->x=x2;p->y=y3;p++;p->x=x3;p->y=y3;
}