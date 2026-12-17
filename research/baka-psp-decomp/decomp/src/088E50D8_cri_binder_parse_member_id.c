typedef struct Node {int x;struct Node*next,*child; int a[5]; int val;} Node;
void cri_binder_set_forest_status(Node*p,int v){while(p){if(p->child)cri_binder_set_forest_status(p->child,v);p->val=v;p=p->next;}}
extern int D_08AE6E0C,D_08AE6E18,D_08AE6E20,D_08AE6E28;
extern char D_08951CD0[],D_08951D24[],D_08951E28[],D_08951E2C[],D_08951E78[];
extern void* cri_binder_allocate_child(int);
extern void cri_report_error(int,char*);
void* criBinderAllocHandle(void){char*e=D_08951CD0;int*p;int*res=0;
if(D_08AE6E28<D_08AE6E18){
p=cri_binder_allocate_child(D_08AE6E0C);e=D_08951D24;res=0;
if(p){int n=D_08AE6E28+1;D_08AE6E20=n>D_08AE6E20?n:D_08AE6E20;D_08AE6E28=n;p[7]=6;p[6]=2;p[8]=2;p[3]=0;res=p;goto done;}}
cri_report_error(0,e);res=0;
done:return res;}
extern char*libc_strstr(char*,char*);
extern int libc_strtol(char*,char**,int);
int cri_binder_parse_member_id(char*s,int*out){char*end;char*p;int v;if(out)*out=-1;if(!s)return 0;p=libc_strstr(s,D_08951E28);if(!p)return 0;v=libc_strtol(p+3,&end,0);if(v<0)return 0;if(out)*out=v;return 1;}
extern int criFormatIdDecimal(int,int);
int cri_binder_format_member_id(int a,int b,int c){char*e=D_08951E2C;
if(!a)goto error;
if(!criFormatIdDecimal(b&0xffff,10000)){e=D_08951E78;a=0;goto error;}return c;
error:cri_report_error(a,e);return 0;}