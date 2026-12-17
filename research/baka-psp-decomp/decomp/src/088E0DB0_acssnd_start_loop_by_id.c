/* identical to movie_start_by_id (matched), with its names changed by decompdecomp */
extern void crifs_format_id_path(char*,u16,char*,s32),acs_start_filename_loop(void*,char*);
void acssnd_start_loop_by_id(void*p,char*a,u16 id){char buf[256];crifs_format_id_path(a,id,buf,256);acs_start_filename_loop(p,buf);}
typedef struct Node {struct Node *parent,*child,*next; s32 c,d,e,f,g,h; char *str;s32 j,k,l,m,n,o;} Node;
void cri_binder_reset_node_fields(Node*p){char*t=p->str;p->f=0;p->g=0;p->h=0;if(t)*t=0;p->m=0;p->j=0;p->c=0;p->d=0;p->k=0;p->l=0;p->o=0;p->e=0;p->n=0;}
void cri_binder_unlink_node(Node*p){Node*q=p->parent;if(q){if(q->child!=p)q->next=p->child;else q->child=p->child;}if(p->child)p->child->parent=q;p->next=0;p->parent=0;p->child=0;}
extern void cri_binder_recycle_node(Node*);
void cri_binder_recycle_tree(Node*p){if(p->next)cri_binder_recycle_tree(p->next);if(p->child)cri_binder_recycle_tree(p->child);cri_binder_recycle_node(p);}
