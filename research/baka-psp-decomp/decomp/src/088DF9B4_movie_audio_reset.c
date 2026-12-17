typedef struct Obj6 Obj6;
typedef struct {void *slot[5];void (*reset)(Obj6*);} Vt6;
struct Obj6 {Vt6*vt;};
typedef struct {s32 a,b,event,c,d,e,f,g;s32 x20,x24,x28,x2c;s32 x30,x34;s32 x38,x3c;s32 x40,x44;Obj6*obj;s32 x4c,x50;s32 x54;} State6;
extern s32 movie_audio_output_iterations,movie_audio_wait_iterations;
extern s32 sceKernelClearEventFlag(s32,u32);
s32 movie_audio_reset(State6*p){movie_audio_output_iterations=0;movie_audio_wait_iterations=0;sceKernelClearEventFlag(p->event,0);p->x20=0;p->x24=0;p->x28=0;p->x2c=0;p->x38=0;p->x3c=0;p->x54=0;p->obj->vt->reset(p->obj);return 0;}
