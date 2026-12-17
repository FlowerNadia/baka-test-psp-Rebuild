typedef struct A6 { void *a,*b; u8 active,pad,count,pad2; s32 c,owner,arr[2],x1c,x20,x24,x28,x2c,x30,x34,x38,x3c,x40,x44,x48,x4c,x50,x54,x58; } A6;
extern void *memset(void*,int,u32);
extern void *ahx_bitreader_create(s32,u32,s32);extern void ahx_bitreader_clear(void*);extern void *ahx_init_decoder_work(u32,s32);
A6 *ahx_stream_create(s32 arg0,s32 n,s32 *src,u32 mem,u32 size) {
 union {u64 pair;struct {A6 *p;u32 next;} v;} cursor;
 u32 end=mem+size; u32 q, t; s32 i;
 cursor.v.p=(A6*)(mem+7);cursor.v.p=(A6*)__builtin_allegrex_ins((u32)cursor.v.p,0,0,3);cursor.v.next=0;
 memset(cursor.v.p,0,0x5c);
 q=(u32)cursor.v.p+0x60;cursor.v.next=q+0x34;
 if(end<cursor.v.next) return 0;
 {
  u32 b=(u32)ahx_bitreader_create(arg0,q,0x34);
  cursor.v.p->b=(void*)b;
  if(b==0) return 0;
 }
 q=cursor.v.next+7;q=__builtin_allegrex_ins(q,0,0,3);
 t=q+0x1250;
 t=(end<t);
 if(t) {ahx_bitreader_clear(cursor.v.p->b);return 0;}
 cursor.v.p->a=ahx_init_decoder_work(q,0x1250);
 if(!cursor.v.p->a) {q=(u32)cursor.v.p->b;ahx_bitreader_clear((void*)q);return 0;}
 cursor.v.p->owner=arg0;cursor.v.p->count=n;
 i=0;if(n>0){ s32 *dst=(s32*)((u8*)cursor.v.p+4); do {dst[i+4]=src[i];i++;}while(i<n); }
 t=0x7fffffff;
 cursor.v.p->x34=t;cursor.v.p->x3c=-1;cursor.v.p->active=1;cursor.v.p->pad=0;cursor.v.p->c=0;
 cursor.v.p->x1c=0;cursor.v.p->x20=0;cursor.v.p->x24=0;cursor.v.p->x28=0;cursor.v.p->x2c=0;cursor.v.p->x30=0;
 cursor.v.p->x40=0;cursor.v.p->x44=0;cursor.v.p->x4c=0;cursor.v.p->x50=0;cursor.v.p->x54=0;cursor.v.p->x58=0;
 return cursor.v.p;
}
