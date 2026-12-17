typedef struct {f32 x,y;} Key;
typedef struct {s32 v;u32 start,duration;s32 done,count;Key*keys;} Timeline;
void key_track_set_key(Timeline*p,s32 i,f32 x,f32 y){if(i>=0&&i<p->count){p->keys[i].x=x;p->keys[i].y=y;if(x==-2.0f){p->done=1;p->count--;}else if(x==-1.0f)p->count--;}}
s32 key_track_find_segment(Timeline*p,u32 time,f32*out){u32 start=p->start,d=p->duration,n=time-start;s32 count=p->count,i=0,r=0;f32 t;Key*k;if(start<time)n--;t=(f32)(n%d)/(f32)d;k=p->keys;for(i=0;i<count;i++,k++){if(k->x<=t)r=i;else break;}if(out)*out=t;return r;}
typedef struct {s16 adjustment;u16 pad;void(*fn)(void*);} Ventry;
typedef struct {s32 a,b,c,flags,col1,col2,col3;Key unused;f32 rest[4];Ventry*vt;} Obj;
extern char gu_light_vtable[];
typedef struct {f32 x,y,z;} Vec;
static void initVec(Vec*p,f32 x,f32 y,f32 z){p->x=x;p->y=y;p->z=z;}
Obj*gu_light_object_init(Obj*p,s32 a,s32 b,s32 c){p->vt=(Ventry*)gu_light_vtable;p->a=a;p->b=b;p->c=c;p->flags=0;p->col1=0x404040;p->col2=0xffffff;p->col3=0x808080;initVec((Vec*)((char*)p+0x1c),0.f,0.f,0.f);initVec((Vec*)((char*)p+0x28),0.f,0.f,0.f);return p;}
extern void gu_set_light_mode(s32);extern void gu_set_light_attenuation(s32,f32,f32,f32);
void gu_light_apply_mode_and_attenuation(Obj*p){Ventry*v=(Ventry*)((char*)p->vt+32);v->fn((char*)p+v->adjustment);gu_set_light_mode(1);if(p->b>0)gu_set_light_attenuation(p->a,.5f,0.f,0.f);}
