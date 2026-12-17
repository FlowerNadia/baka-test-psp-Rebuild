typedef struct State State; typedef struct Obj Obj;typedef struct Node Node;
struct State{s32 state;u8 pad[0x20];s32 key;u8 pad28[0xC];s32 value;};
struct Node{u8 pad[0x1E0];State*st;};
struct Obj{u8 pad[0x1C];s32 type;u8 pad20[0x1C];Node*node;};
extern Obj*cri_binder_lookup_bind_id(s32);
static inline Node*sel(Node*n,s32 v){Node*r=0;if(!v)r=n;return r;}
Node*cri_binder_follow_cpk_source(Obj*x){Node*n;State*t;loop:n=x->node;if(!n)return 0;if(x->type==2)return sel(n,0);if(__builtin_expect(x->type!=3,0))return 0;t=n->st;if(__builtin_expect(!t,0))return 0;if(t->key){x=cri_binder_lookup_bind_id(t->key);if(x)goto loop;t=n->st;}return sel(n,t->state^2);}