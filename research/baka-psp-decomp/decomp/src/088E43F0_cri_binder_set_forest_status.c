typedef struct Node {int x;struct Node*next,*child; int a[5]; int val;} Node;
void cri_binder_set_forest_status(Node*p,int v){while(p){if(p->child)cri_binder_set_forest_status(p->child,v);p->val=v;p=p->next;}}
extern int D_08AE6E0C,D_08AE6E18,D_08AE6E20,D_08AE6E28;
extern char D_08951CD0[],D_08951D24[],D_08951E28[],D_08951E2C[],D_08951E78[];
extern void* cri_binder_allocate_child(int);
extern void cri_report_error(int,char*,...);
void* criBinderAllocHandle(void){char*error=D_08951CD0; int*p;
 if(D_08AE6E28<D_08AE6E18){p=cri_binder_allocate_child(D_08AE6E0C);error=D_08951D24;
 if(p){int n=D_08AE6E28+1; D_08AE6E20=D_08AE6E20>n?D_08AE6E20:n; D_08AE6E28=n;p[7]=6;p[8]=2;p[6]=2;p[3]=0;return p;}}
 cri_report_error(0,error); return 0;
}
extern char*libc_strstr(char*,char*);
extern int libc_strtol(char*,char**,int,int);
int cri_binder_parse_member_id(char*s,int*out){char*end;char*p;int v,ok=0;if(out)*out=-1;if(s){p=libc_strstr(s,D_08951E28);if(p){v=libc_strtol(p+3,&end,0,0);if(v>=0){if(out)*out=v;ok=1;}}}return ok;}
extern int criFormatIdDecimal(int,int);
int cri_binder_format_member_id(int a,int b,int c){char*e=D_08951E2C; b&=0xffff;if(a){int r=criFormatIdDecimal(b,10000);e=D_08951E78;if(r)return c;}cri_report_error(0,e);return 0;}