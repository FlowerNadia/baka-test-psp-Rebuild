typedef struct {s16 x,y;} Pt;
typedef struct {s32 type; char pad[12]; s16 x,y; char pad2[12]; Pt *a,*b; char pad3[16]; Pt data[32];} Obj;
extern Obj *window_slots[];
extern u8 window_cell_point_indices[][4];
extern Pt window_quad_points[4];
extern void window_begin_open(Obj*,s32,s32);
/* Callee takes promoted ints: expect removal of redundant a2 move. */ void window_slot_begin_open(u8 n,s16 x,s16 y){s16 a=x,b=y;Obj *p=window_slots[n];if(p && n<32)window_begin_open(p,a,b);}
void window_gather_quad_points(Pt *p,s32 n){const u8 *ix=window_cell_point_indices[n];Pt *out=window_quad_points;Pt *q=p+ix[0];int k; s32 x=q->x;k=ix[1];out[0].x=x;out[0].y=q->y;q=p+k;x=q->x;k=ix[2];out[1].x=x;out[1].y=q->y;q=p+k;x=q->x;k=ix[3];out[2].x=x;out[2].y=q->y;q=p+k;out[3].x=q->x;out[3].y=q->y;}
Obj *window_init_point_buffers(Obj *p,s32 x,s32 y){p->type=4;p->x=x;p->y=y;p->a=(Pt*)((char*)p+0x38);p->b=p->a+16;return p;}