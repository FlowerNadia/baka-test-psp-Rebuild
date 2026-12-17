extern u16 **text_block_string_banks[];
u16*text_block_lookup_string(u8 a,u16 b){return text_block_string_banks[a][b];}
u8 text_block_string_length(u8 a,u16 b){u16*p=text_block_lookup_string(a,b);u8 n=0;while(*p!=65535){p++;n++;}return n;}
typedef struct {u8 a,b,c,d;s16 e,f;u8 g,h,i,j,k,l,m,n;s16 o,p;u8 data[640];s16 q,r,x,y;} Obj;
extern void *memset(void*,s32,u32);
void text_block_reset(Obj*p){p->a=0;p->b=0;p->c=0;p->d=0;p->e=255;p->f=0;p->g=18;p->h=0;p->i=0;p->j=0;p->k=0;p->l=1;p->m=0;p->o=0;memset(p->data,0,640);p->x=0;p->y=0;}
void text_block_init(Obj*p,u8 a,u8 b,s16 x,s16 y,u16 c){text_block_reset(p);p->i=a;p->g=b;p->x=x;p->y=y;p->o=c;p->j=1;p->q=(u8)b;p->r=(u8)b;}