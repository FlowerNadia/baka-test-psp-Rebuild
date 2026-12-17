typedef struct {char pad[24];s32 *a,*b,*c,*d,*e; s32 na,nb,nc,nd,ne;} Obj;
extern s32 gmo_grow_pointer_table(s32**,s32,s32);
extern s32 gmo_replace_texture(Obj*,s32,s32,s32),gmo_replace_motion(Obj*,s32,s32,s32);
extern s32 gmo_bone_retain_or_clone(s32,s32,s32);extern void gmo_bone_release(s32);
s32 gmo_get_part(Obj*p,s32 i){s32 r;i&=4095;r=0;if(p){s32 v=0;if(i<p->nb)v=p->b[i];r=v;}return r;}
s32 gmo_resize_texture_table(Obj*p,s32 n){s32 old,i;if((p==0) | (n<0))return 0;old=p->nd;for(i=n;i<old;i++)gmo_replace_texture(p,i,0,0);if(!gmo_grow_pointer_table(&p->d,old,n))return 0;p->nd=n;return 1;}
s32 gmo_resize_motion_table(Obj*p,s32 n){s32 old,i;if((p==0) | (n<0))return 0;old=p->ne;for(i=n;i<old;i++)gmo_replace_motion(p,i,0,0);if(!gmo_grow_pointer_table(&p->e,old,n))return 0;p->ne=n;return 1;}
s32 gmo_replace_bone(Obj*p,s32 i,s32 a,s32 b){s32 r;i&=4095;r=0;if(p){if(i<p->na){s32 old=p->a[i];s32 v=gmo_bone_retain_or_clone(a,b,0);gmo_bone_release(old);r=v;p->a[i]=v;}}return r;}
typedef struct {char pad[0x24];void *a,*b; s32 x,y,na,nb;} BufObj;extern s32 gmo_replace_array(void**,s32);extern void *libc_copy_bytes(void*,const void*,s32);
s32 gmo_bone_set_skin_bone_ids(BufObj*p,const void*src,s32 n){if(p->na!=n){if(!gmo_replace_array(&p->a,n<<2)){p->na=0;return 0;}p->na=n;}if(src)libc_copy_bytes(p->a,src,n<<2);return 1;}
s32 gmo_bone_set_skin_matrices(BufObj*p,const void*src,s32 n){if(p->nb!=n){if(!gmo_replace_array(&p->b,n<<6)){p->nb=0;return 0;}p->nb=n;}if(src)libc_copy_bytes(p->b,src,n<<6);return 1;}
