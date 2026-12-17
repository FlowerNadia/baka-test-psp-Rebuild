typedef struct Node {u8 pad[16];u16 *ref;s32 refs,flags;void *a,*b;s32 na,nb;f32 x,y,z;s32 mode;f32 u,v;} Node;
extern Node *gmo_motion_create(s32);extern void gmo_motion_release(Node*),gmo_copy_owner_link(Node*,Node*);extern s32 gmo_copy_pool0_array(void*,void*,s32);
Node *gmo_motion_retain_or_clone(Node *p,s32 flags){
Node *result=0,*n;
if(p){result=p;if(!(flags&0x803)){p->refs++;}else{
n=gmo_motion_create(0);result=0;if(n){
gmo_copy_owner_link(n,p);
{u16 *r=p->ref;if(r){n->ref=r;(*r)++;}}
if(gmo_copy_pool0_array(&n->a,p->a,p->na*4)){if(__builtin_expect(gmo_copy_pool0_array(&n->b,p->b,p->nb*4)!=0,0)){
volatile Node *q=p;f32 last=p->v;*(volatile f32*)&n->x=p->x;result=n;n->flags=p->flags;n->na=q->na;n->nb=q->nb;n->y=q->y;n->z=q->z;n->mode=q->mode;n->u=q->u;n->v=last;
}else{goto fail;}}else{fail:gmo_motion_release(n);result=0;}
}
}}
return result;}