typedef union {float f;u32 u;} Bits;
typedef struct {float x,y,z;} Vec;
typedef struct {Vec pos,rot,scale;} Model;
typedef struct {u8 pad[0x138];Model *a,*b;} State;
extern State board_scene_state;
extern u32 D_FF404040;
extern void gmo_object_set_ambient_color(Model*,void*);
static inline Vec make(float x,float y,float z){Vec v;v.x=x;v.y=y;v.z=z;return v;}
static inline void set(Vec*v,float x,float y,float z){*v=make(x,y,z);}
static inline void rotate(Vec*v,float y,float z,float x){*v=make(x,y,z);}
static inline void rot2(float x,float y,float z,Vec*v){*v=make(x,y,z);}
void board_init_wheel_models(void){
 set(&board_scene_state.a->scale,1.f,1.f,1.f);
 set(&board_scene_state.a->pos,0.f,3.f,1.f);
 {Vec r=make(0.610865294f,0.f,0.f);board_scene_state.a->rot=r;}
 gmo_object_set_ambient_color(board_scene_state.a,&D_FF404040);
 set(&board_scene_state.b->scale,1.f,1.f,1.f);
 set(&board_scene_state.b->pos,0.f,3.f,1.f);
 rot2(0.610865294f,0.f,0.f,&board_scene_state.b->rot);
 gmo_object_set_ambient_color(board_scene_state.b,&D_FF404040);
}