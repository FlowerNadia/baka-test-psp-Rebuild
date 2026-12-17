extern s32 libc_cstring_length(s8*);
extern s32 cpk_compare_path_spans(s8*,s32,s8*,s32);
extern s32 cpk_gtoc_read_group(s32,void*,s32);
extern s32 cpk_gtoc_measure_path_component(s8*,s32*,s32*);
typedef struct {s8 *s;s32 next;s32 child;} PathNode;
s32 cpk_gtoc_resolve_group_path(s32 a,PathNode *p,s8 *path){s32 off=0,len=0,total,n,r=0,t;s8 *chunk;if(path&&*path){total=libc_cstring_length(path);cpk_gtoc_read_group(a,p,0);n=-p->child;while(cpk_gtoc_measure_path_component(path,&off,&len)==1){r=-1;chunk=path+off;if(n<=0)goto done;for(;;){cpk_gtoc_read_group(a,p,n);if(!cpk_compare_path_spans(p->s,libc_cstring_length(p->s),chunk,len))break;n=p->next;if(n<=0){r=-1;goto done;}}t=p->child;if(t>=0||off+len>=total){r=n;goto done;}off=len-~off-1;n=-t;}r=-1;}done:return r;}
