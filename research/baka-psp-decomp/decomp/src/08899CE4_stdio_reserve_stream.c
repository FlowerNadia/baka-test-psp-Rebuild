typedef struct Owner Owner;typedef struct Rec{u32 a,b,c;s16 used,index;u32 d,e,f;u8 pad[0x14];u32 g,h;u8 pad2[0xc];u32 i,j;u8 pad3[8];Owner*owner;}Rec;
typedef struct Block{struct Block* volatile next;s32 count;Rec*records;}Block;
struct Owner{s32 error;u8 pad[0x34];s32 ready;u8 pad2[0x19c];Block block;};
extern Block*func_08899BE0(Owner*,s32);extern void stdio_init_standard_streams(Owner*);
Rec*stdio_reserve_stream(Owner*p){Block*b;Rec*r;s32 n;s32 ready=p->ready;if(!ready)stdio_init_standard_streams(p);b=&p->block;r=b->records;n=b->count;
scan:n--;if(n>=0){do{n--;if(!r->used)goto found;r++;}while(n>=0);}
if(!b->next){Block*next=func_08899BE0(p,4);b->next=next;if(!next){p->error=12;return 0;}}
b=b->next;r=b->records;n=b->count;goto scan;
found:r->used=1;r->a=0;r->c=0;r->b=0;r->d=0;r->e=0;r->f=0;r->index=-1;r->g=0;r->h=0;r->i=0;r->j=0;r->owner=p;return r;}