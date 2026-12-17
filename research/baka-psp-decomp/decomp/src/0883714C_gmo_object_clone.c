typedef struct {s32 x,y,z;} V371;
typedef struct {V371 a,b,c;s32 handle,pad;f32 value;s32 flags;} Obj371;
extern void *game_heap_free(s32);
extern void gmo_object_reset(Obj371*);
extern void gmo_install_heap_callbacks(void);
extern s32 gmo_retain_or_clone_resource(s32,s32);
Obj371*gmo_object_clone(Obj371*src,s32 arg){Obj371 *out=0,*p=game_heap_free(0x34);if(p){p->handle=0;gmo_object_reset(p);out=p;}gmo_install_heap_callbacks();out->handle=gmo_retain_or_clone_resource(src->handle,arg);out->a=src->a;out->b=src->b;out->c=src->c;out->value=src->value;out->flags=src->flags;return out;}