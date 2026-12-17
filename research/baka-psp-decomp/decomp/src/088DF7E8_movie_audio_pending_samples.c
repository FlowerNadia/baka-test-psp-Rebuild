typedef struct IOObj IOObj;
typedef struct IOVTable {void *pad[5];void(*reset)(IOObj*);void(*read)(IOObj*,s32,s32,void*);void *pad1;void(*consume)(IOObj*,s32,void*);s32(*count)(IOObj*,s32);} IOVTable;
struct IOObj {IOVTable *vt;};
typedef struct IOState {s32 f0;s32 f1;s32 f2;s32 f3;s32 f4;s32 f5;s32 f6;s32 f7;s32 f8;s32 f9;s32 f10;s32 f11;s32 f12;s32 f13;s32 f14;s32 f15;s32 f16;s32 f17;IOObj *obj;void *buffer;s32 x50,x54;} IOState;
extern s32 movie_audio_wait_iterations,movie_audio_output_iterations,movie_audio_output_active;
extern s32 sceKernelClearEventFlag(s32,u32);
extern s32 audio_output_panned_blocking(s32,void*,void*,void*);
s32 movie_audio_reset(IOState *a){IOObj *o;movie_audio_wait_iterations=0;movie_audio_output_iterations=0;sceKernelClearEventFlag(a->f2,0);o=a->obj;a->f8=0;a->f9=0;a->f10=0;a->f11=0;a->f14=0;a->f15=0;a->x54=0;o->vt->reset(o);return 0;}
s32 movie_audio_output_chunk(IOState *a){struct {void *data;u32 size;} p; a->obj->vt->read(a->obj,1,0x200,&p);if(p.size!=0x200)return 0;if(!p.data)return 0;movie_audio_output_active=1;audio_output_panned_blocking(a->f0,a->buffer,a->buffer,p.data);movie_audio_output_active=0;a->f11++;a->obj->vt->consume(a->obj,0,&p);return p.size;}
extern s32 movie_audio_ready_bytes(IOState*);
s32 movie_audio_pending_samples(IOState *a){s32 n=a->f10<<11;return n+movie_audio_ready_bytes(a)/4;}
