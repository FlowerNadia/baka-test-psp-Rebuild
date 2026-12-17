typedef struct ObjAC ObjAC;
typedef struct {void*pad[9];s32(*query)(ObjAC*,s32);} VtAC;
struct ObjAC{VtAC*vt;};
typedef struct {s8 used;u8 p0[3];s32 count;ObjAC*refs[2];void*stream;s32 a,b,c,d,e,f;u8 flag,countbyte,x,mode,y,z,ready,other;u32 last;} HandleAC;
extern HandleAC psprna_handles[16];
extern u8 D_08ADB20C;
extern void*pspm_create_player(s32,s32,ObjAC**);
HandleAC*psprna_create(ObjAC**list,s32 count){
HandleAC*p; s32 i,t;
for(i=0;i<16;i++){p=&psprna_handles[i];if(!p->used)break;}
if(i==16)return 0;
*(u32*)p=0;i=0;
p->refs[0]=0;p->refs[1]=0;p->stream=0;p->a=0;p->b=0;p->c=0;p->d=0;p->e=0;p->f=0;
*(u32*)&p->flag=0;*(u32*)&p->y=0;p->last=0;
p->count=count;
if(count>0){ObjAC**refs=p->refs;for(;i<count;i++)refs[i]=list[i];}
p->stream=pspm_create_player((s8)p->mode,count,list);
if(!p->stream)return 0;
p->countbyte=count;p->flag=0;p->mode=D_08ADB20C;p->other=0;p->z=0;p->ready=1;
p->f=0;p->d=0;p->e=0;p->a=0;
t=list[0]->vt->query(list[0],1);
p->c=t+list[0]->vt->query(list[0],0);
p->used=1;return p;
}
