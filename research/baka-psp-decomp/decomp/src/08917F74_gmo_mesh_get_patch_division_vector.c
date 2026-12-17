typedef struct {char pad[24];s32 *a,*b,*c,*d,*e;s32 na,nb,nc,nd,ne;} Obj;
extern s32 gmo_grow_pointer_table(s32**,s32,s32);extern s32 gmo_replace_texture(Obj*,s32,s32,s32);
s32 gmo_resize_texture_table(Obj*p,s32 n){s32 old,i;if((p==0)|(n<0))return 0;old=p->nd;for(i=n;i<old;i++)gmo_replace_texture(p,i,0,0);if(!gmo_grow_pointer_table(&p->d,old,n))return 0;p->nd=n;return 1;}
typedef struct{char pad0[8];u32 *cmd;char padc[0xcc];s32 lo,hi,offset;} Cmd;
extern struct {float a,b;} D_08956820;
void gu_set_context_depth_range(Cmd*p,s32 a,s32 b){float mid=(float)(a+b)*D_08956820.b;s32 low=a,high=b;u32*cmd,*next;union{float f;u32 u;}x,y;x.f=mid-(float)a;p->lo=a;p->hi=b;if(a>=b){low=b;high=a;}y.f=mid+(float)p->offset;cmd=p->cmd;next=cmd+1;cmd[0]=(x.u>>8)|0x44000000;p->cmd=next+3;next[0]=(y.u>>8)|0x47000000;next[1]=low|0xd6000000;next[2]=high|0xd7000000;}
void gmo_mesh_set_patch_division_vector(s32*p,s32*q){if(p){p[12]=q[0];p[13]=q[1];p[14]=q[2];p[15]=q[3];}}
s32 *gmo_mesh_get_patch_division_vector(s32*p){s32*r=0;if(p)r=(p[2]&1)?p+12:0;return r;}