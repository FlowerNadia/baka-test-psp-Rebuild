typedef struct {s16 x,y;} Pt;
typedef struct {s32 type; char pad[12]; s16 x,y; char pad2[12]; Pt *a,*b; char pad3[16]; Pt data[32];} Obj;
extern Obj *window_slots[];
extern u8 window_cell_point_indices[][4];
extern Pt window_quad_points[4];
extern void window_begin_open(Obj*,s16,s16);
void window_slot_begin_open(u8 n,s16 x,s16 y){s32 a=x,b=y; Obj *p=window_slots[n];if(p && n<32)window_begin_open(p,a,b);}
void window_move_grid(Obj *p,s16 x,s16 y){Pt *a=p->a,*b=p->b;s16 dx=x-a->x,dy=y-a->y;int i=0;do {s32 xx,yy;i++;xx=a->x+dx;b->x=xx;a->x=xx;yy=a->y+dy;a->y=yy;b->y=yy;b++;a++;}while(i<16);}
void window_gather_quad_points(Pt *p,s32 n){const u8 *ix=window_cell_point_indices[n];Pt *q=p+ix[0];window_quad_points[0].x=q->x;window_quad_points[0].y=q->y;q=p+ix[1];window_quad_points[1].x=q->x;window_quad_points[1].y=q->y;q=p+ix[2];window_quad_points[2].x=q->x;window_quad_points[2].y=q->y;q=p+ix[3];window_quad_points[3].x=q->x;window_quad_points[3].y=q->y;}
Obj *window_init_point_buffers(Obj *p,s32 x,s32 y){Pt *q;p->type=4;p->x=x;q=p->data;p->y=y;p->a=q;p->b=q+16;return p;}