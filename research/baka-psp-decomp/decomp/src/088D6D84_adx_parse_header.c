typedef struct Entry {u16 a,b;u32 c,d,e,f;}Entry;
typedef struct Header {s8 a,b,c,count;u32 d,e;u16 f;s16 entries;Entry items[1];char tail[24];s8 type,other;}Header;
extern void adx_read_channel_extension(u8*,void*);

static inline u32 be32(u8*p){return (p[0]<<24)|(p[1]<<16)|(p[2]<<8)|p[3];}
static inline s32 be16(u8*p){return (p[0]<<8)|p[1];}
s32 adx_parse_header(u8*p,s32 size,s32*out,Header*h) {
s32 n,i,magic;Header*e;u8*q;
if(out)*out=0;
if(size<4)return -1;
magic=((p[0]<<8)|p[1]);p+=2;if(magic!=0x8000)return -4;
n=((p[0]<<8)|p[1]);p+=2;if(out)*out=n;
if(!h)return 0;
if(size<n+4)return -2;
n-=6;if(n<16)return -2;n-=16;
h->a=p[0];h->b=p[1];h->c=p[2];h->count=p[3];
h->d=((p[4]<<24)|(p[5]<<16)|(p[6]<<8)|p[7]);h->e=((p[8]<<24)|(p[9]<<16)|(p[10]<<8)|p[11]);h->f=((p[12]<<8)|p[13]);
h->type=(s8)p[14];h->other=p[15];p+=16;
if(h->type==4){p+=12;n-=12;}
if(n<4)return 0;
h->entries=((p[2]<<8)|p[3]);p+=4;
if(n<h->entries*20)return 0;
i=0;if(h->entries>0){e=h;do{
e->items[0].a=((p[0]<<8)|p[1]);e->items[0].b=((p[2]<<8)|p[3]);e->items[0].c=((p[4]<<24)|(p[5]<<16)|(p[6]<<8)|p[7]);e->items[0].d=((p[8]<<24)|(p[9]<<16)|(p[10]<<8)|p[11]);e->items[0].e=((p[12]<<24)|(p[13]<<16)|(p[14]<<8)|p[15]);e->items[0].f=((p[16]<<24)|(p[17]<<16)|(p[18]<<8)|p[19]);
i++;e=(Header*)((u8*)e+20);
}while(i<h->entries);}
n-=h->entries*20;
i=0;if(h->count>0){q=(u8*)h+36;do{
if(n<12)return 0;
adx_read_channel_extension(p,q);p+=12;n-=12;i++;q+=12;
}while(i<h->count);}
return 0;
}