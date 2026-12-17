typedef struct {s32 x,p;u8 pad[0x58c];s32 a,b,c,d,e,f,g,h,i,j,k,l,m,n,o;} SaveState;
extern SaveState savedata_work;extern u8 D_000286FC[];
void savedata_attach_media(void){SaveState*s=&savedata_work;s32 p=s->p;if(p){s->a=p;s->b=0x4dec;s->c=0x4dec;s->e=0;s->f=0;s->g=0;s->i=p+0x4dec;s->j=(s32)D_000286FC;s->k=(s32)D_000286FC;s->m=0;s->n=0;s->o=0;}}