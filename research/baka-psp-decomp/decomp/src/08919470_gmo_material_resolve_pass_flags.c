typedef struct Node194 {s32 pad[3];s32 kind;s32 pad2[8];s32 a,b;} Node194;
typedef struct State194 {s32 pad[6];u32 flags;Node194*nodes[8];s32 count;s32 pad2[3];u32 x;s32 gap;u32 y;s32 gap2;u32 z;} State194;
typedef union {u32 v;struct{u32 lo:24;u32 hi:8;} b;} Color194;
void gmo_material_resolve_pass_flags(State194*p){Node194*r; s32 n,k;Node194**q;Color194 c;c.v=p->x;c.v=__builtin_allegrex_ins(c.v,0,0,24);
if(c.v!=0){if(!(p->flags&1))p->flags|=0x10000;}
c.v=p->y;c.v=__builtin_allegrex_ins(c.v,0,24,8);if(c.v!=0){if(!(p->flags&4))p->flags|=0x40000;}
c.v=p->z;c.v=__builtin_allegrex_ins(c.v,0,0,24);if(c.v!=0){if(!(p->flags&16))p->flags|=0x100000;}
r=0;if(p->count>0){n=p->count;k=0x82;q=p->nodes;do{Node194*t=*q;n--;q++;if(t->kind==k)r=t;}while(n);if(r){u32 f=p->flags;r->a=(f&2)?0:2;r->b=(f&8)?0:4;}}}