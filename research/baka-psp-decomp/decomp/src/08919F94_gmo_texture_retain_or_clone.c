typedef struct Obj19 {u8 pad[16];s32 handle,refs,field18;} Obj19;
extern Obj19 *gmo_texture_create(s32);
extern void gmo_texture_release(Obj19*);
extern s32 gmo_texture_is_animated(void);
extern void gmo_copy_owner_link(Obj19*,Obj19*);
extern s32 gim_texture_retain_or_clone(s32,s32);
Obj19 *gmo_texture_retain_or_clone(Obj19 *a,s32 flags) {
Obj19 *p; s32 old,h;
if(!a)return NULL;
if(flags&2){if(gmo_texture_is_animated())flags|=1;}
if(!(flags&0x401)){a->refs++;return a;}
p=gmo_texture_create(0); if(!p)return NULL;
gmo_copy_owner_link(p,a); old=a->handle;h=gim_texture_retain_or_clone(old,2);
if((h==0)&(old!=0)){gmo_texture_release(p);return NULL;}
p->handle=h;p->field18=a->field18;return p;
}