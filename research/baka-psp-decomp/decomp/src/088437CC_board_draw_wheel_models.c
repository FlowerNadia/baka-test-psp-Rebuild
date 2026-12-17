typedef struct {u32 x,y,z;} I437;
typedef struct {f32 x,y,z;} V437;
typedef struct {u32 a,b,c;V437 v;} Light437;
typedef struct {u32 a,b,c;u32 enabled;Light437 light;u32 pad[3];void *vt;} Mat437;
typedef struct {u8 p[12];V437 rot,scale;} Obj437;
typedef struct {u8 pad[0x138];Obj437 *a,*b;} State437;
extern State437 board_scene_state;
extern f32 (*D_0893C00C[])(u8);
extern u8 gu_light_vtable[],D_FF808080[],D_20101010[];
void gmo_begin_render_state(void);
void gu_light_object_init(Mat437*,s32,s32,s32);
void gu_light_dispatch_apply(Mat437*);
void gmo_object_draw(Obj437*);
void gmo_end_render_state(void);
void board_draw_wheel_models(void) {
 V437 tmp;
 V437 v;
 Mat437 m;
 Light437 l;
 struct P437 {u8 a[10];s16 id;u8 b[6];u8 active;};
 struct P437 *p=(struct P437*)((u8*)&board_scene_state+0xcc);
 f32 scale;
 if(((u8*)p)[1] && p->active) {
  scale=D_0893C00C[3]((u8)p->id)*0.35f;
  gmo_begin_render_state();
  tmp.x=scale;tmp.y=scale;tmp.z=scale;
  *(I437*)&board_scene_state.a->scale=*(I437*)&tmp;
  gu_light_object_init(&m,0,0,6);
  l.a=0xff808080;l.b=-1;l.c=0x20101010;
  v.x=-0.3f;v.y=1.5f;v.z=0.9f;
  l.v=v;
  m.enabled=1;
  m.light=l;
  gu_light_dispatch_apply(&m);
  gmo_object_draw(board_scene_state.a);
  tmp.x=scale;tmp.y=scale;tmp.z=scale;
  *(I437*)&board_scene_state.b->scale=*(I437*)&tmp;
  tmp.x=0.6108653f;tmp.y=3.1415927f;tmp.z=0.0f;
  *(I437*)&board_scene_state.b->rot=*(I437*)&tmp;
  gmo_object_draw(board_scene_state.b);
  gmo_end_render_state();
  m.vt=gu_light_vtable;
 }
}