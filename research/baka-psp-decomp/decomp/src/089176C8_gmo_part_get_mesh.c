typedef struct {u8 pad[24];s32 *a,*b,*c,*d,*e;s32 na,nb,nc,nd,ne;} Obj;
extern s32 gmo_grow_pointer_table(s32**,s32,s32),gmo_replace_motion(Obj*,s32,s32,s32);
s32 gmo_resize_motion_table(Obj*p,s32 n){s32 old,i;if((p==0)|(n<0))return 0;old=p->ne;for(i=n;i<old;i++)gmo_replace_motion(p,i,0,0);if(!gmo_grow_pointer_table(&p->e,old,n))return 0;p->ne=n;return 1;}
typedef struct{u8 pad[0x20];s32 *a,*b;s32 na,nb;} ListPair;
s32 gmo_part_get_vertex_array_count(ListPair*p){s32 r=0;if(p)r=p->nb;return r;}
s32 gmo_part_get_mesh(ListPair*p,s32 i){s32 r;i&=0xfff;r=0;if(p){s32 v=0;if(i<p->na)v=p->a[i];r=v;}return r;}
s32 gmo_part_get_vertex_array_chunk(ListPair*p,s32 i){s32 r;i&=0xfff;r=0;if(p){s32 v=0;if(i<p->nb)v=p->b[i];r=v;}return r;}