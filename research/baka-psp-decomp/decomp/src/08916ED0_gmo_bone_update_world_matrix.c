typedef struct {u32 w[16];} Mat4;
typedef struct Node {char pad0[0x18];u32 flags;char pad1c[0x20];s32 index;char pad40[0x30];float v70[4],v80[4],v90[4],vA0[4];Mat4 local,world;float v130[4];} Node;
typedef struct Scene {char p0[0x18];Node**nodes;char p1c[0x10];s32 count;char p30[0x24];u32 flags;char p58[0x18];Mat4 matrix;} Scene;
extern float D_08956E00[];
extern void gmo_mat4_multiply(Mat4*,Mat4*,Mat4*);
extern void gmo_build_local_transform(Mat4*,float*,float*,float*,u32);
extern u32 gmo_propagate_bone_scale(Mat4*,float*,float*,u32,float*,float*,u32);
extern void gmo_apply_scaled_pivot(Mat4*,float*,float*,float*);
void gmo_bone_update_world_matrix(Node*p,Scene*s){
    u32 f=p->flags,pf;
    Node*parent;
    int idx;
    Mat4 *world;
    if(f&0x40000000){
        f=__builtin_allegrex_ins(f,0,30,1);
        if(!(f&0x40)) gmo_build_local_transform(&p->local,p->v80,p->v90,p->vA0,f);
    }
    world=&p->world;
    *world=p->local;
    idx=p->index;
    idx&=0xfff;
    parent=0;
    if(idx<s->count) parent=s->nodes[idx];
    pf=parent?parent->flags:0;
    if((f|pf)&0x80000018){
        u32 old=f;
        f=gmo_propagate_bone_scale(world,p->v130,p->vA0,old,parent->v130,parent->vA0,pf);
    }
    if(f&0x80){
        float *scale=p->v130,*pscale=parent?parent->v130:D_08956E00;
        gmo_apply_scaled_pivot(world,p->v70,scale,pscale);
    }
    if(parent) gmo_mat4_multiply(world,&parent->world,world);
    else if(s->flags&1) gmo_mat4_multiply(world,&s->matrix,world);
    p->flags=f|0x20000000;
}
