typedef struct Ref279 {u16 tag,refs;} Ref279;
typedef struct Obj279 {s32 refs;u8 pad4[8];Ref279*a,*b;void*x,*y;u8 pad1c[56];Ref279**items;s32 count;u8 pad5c[52];} Obj279;
void*gim_alloc_object(s32);Obj279*gim_texture_create(s32);void gim_texture_release(Obj279*);s32 gim_texture_is_animated(void);
Obj279*gim_texture_retain_or_clone(Obj279*o,s32 flags){Obj279*r=0,*p;s32 i;
if(o){if(flags&2){flags &= ~2;if(gim_texture_is_animated())flags|=1;}
r=o;if(flags==0)o->refs++;else{p=gim_texture_create(0);r=0;if(p){*p=*o;p->refs=1;if(p->a)p->a->refs++;if(p->b)p->b->refs++;p->x=0;p->y=0;if(p->count>0){p->items=gim_alloc_object(p->count*4);if(p->items){for(i=0;i<p->count;i++){Ref279*item=o->items[i];p->items[i]=item;item->refs++;}goto success;}else{p->count=0;gim_texture_release(p);r=0;}}else {success:r=p;}}}}return r;}
