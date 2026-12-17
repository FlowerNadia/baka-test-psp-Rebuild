extern void *window_slots[32];
extern void window_set_render_depth(void*,s32);
static inline void sendit(s32 b,void*p){window_set_render_depth(p,b);} void window_slot_set_render_depth(s32 a,s32 b){s32 i=a&255;void*p=window_slots[i];if(p&&i<32)sendit(b,p);}
extern void (*D_08949510)(void (*)());
s32 module_stop(void){if(&D_08949510!=NULL)D_08949510(D_08949510);return 0;}
extern s32 sceIoOpen(const char*,s32,s32);
s32 psp_open_posix_flags(const char *path,s32 flags,...){__builtin_va_list ap;s32 f=0;__builtin_va_start(ap,flags);switch(flags&3){case 0:f=1;break;case 2:f=3;break;case 1:f=2;break;}{s32 t=(flags&512)|((flags&8)?f|256:f);s32 u=(flags&1024)|t;s32 v=(flags&2048)|u;f=(flags&0x4000)?v|4:v;}return sceIoOpen(path,f,0644);}
typedef struct {s32 a,b;s16 x,y,z,w;} Rec;
typedef struct {s16 x,y;} Pair;
void window_build_quad_vertices(Rec *d,Pair *p,s32 *s,s32 z,s32 b){s32 *q=s;u8 i=0;do{d->a=*q;d->b=b;d->x=p[i].x;d->y=p[i].y;d->z=z;d->w=0;i++;q++;d++;}while(i<4);}
