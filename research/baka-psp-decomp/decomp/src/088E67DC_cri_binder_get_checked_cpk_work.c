typedef struct State State;typedef struct Node Node;typedef struct Obj Obj;
struct State{s32 state;};struct Node{u8 pad[0x1E0];State*st;};struct Obj{u8 pad[0x1C];s32 type;u8 pad20[0x1C];Node*node;};
extern s32 cpk_mount_get_table_check_flag(void*);
static inline Node *select_node(Node*n,s32 v){Node*r=0;if(v==0)r=n;return r;}
static inline Node *ready_node(Node*n){return select_node(n,cpk_mount_get_table_check_flag((u8*)n+32)^1);}
Node*cri_binder_get_checked_cpk_work(Obj*a){Node*n=a->node;if(!n)return 0;
if(__builtin_expect(a->type==2,0))return ready_node(n);
if(__builtin_expect(a->type!=3,0))return 0;
{State*t=n->st;if(__builtin_expect(!t,0))return 0;return select_node(n,t->state^2);}}