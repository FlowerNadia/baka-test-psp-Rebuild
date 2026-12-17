typedef struct State State; typedef struct Obj Obj;typedef struct Node Node;
struct State{s32 state;u8 pad[0x20];s32 key;u8 pad28[0xC];s32 value;};
struct Node{u8 pad[0x1E0];s32 st;};
struct Obj{u8 pad[0x1C];s32 type;u8 pad20[0x1C];Node*node;};
extern Obj*cri_binder_lookup_bind_id(s32);
extern s32 cpk_mount_get_table_check_flag(void*);
extern void cri_report_error_code(s32,char*,s32);
extern char D_089520B0[];
extern void cri_binder_begin_path_open(s32,s32*,s32*,s32*);
void cri_binder_start_aux_open(s32*p){s32 out;s32 a=p[10];p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0;p[7]=0;p[12]=0;p[9]=0;p[8]=a;out=0;cri_binder_begin_path_open(a,p+11,p+12,&out);if(out)p[0]=6;p[13]=out;}
Node*cri_binder_follow_cpk_source(Obj*a){Node*n;Node*r;State*t;Obj*x=a;loop:n=x->node;r=0;if(n&&(r=n,x->type!=2)&&(r=0,x->type==3)){t=((State*)n->st);if(t){if(t->key){x=cri_binder_lookup_bind_id(t->key);if(x)goto loop;t=((State*)n->st);}r=0;{s32 v=t->state^2;r=(Node*)(v ? 0 : (u32)n);}}}return r;}
Node*cri_binder_get_checked_cpk_work(Obj*a){Node*n=a->node;Node*r=0;s32 v;if(!n)goto done;if(a->type==2){v=cpk_mount_get_table_check_flag((u8*)n+32)^1;goto test;}if(a->type!=3)goto done;{State*t=(State*)n->st;if(!t)goto done;v=t->state^2;}test:r=0;if(v==0)r=n;done:return r;}
s32 cri_binder_mark_aux_fallback(s32 a,s32 b){Obj*p=cri_binder_lookup_bind_id(a);Node*n;s32 r;if(!p){cri_report_error_code(0,D_089520B0,-2);r=-2;goto done;}if(p){n=cri_binder_get_checked_cpk_work(p);r=0;if(n&&p->type!=2){((State*)n->st)->state=5;((State*)n->st)->value=b;}}done:return r;}