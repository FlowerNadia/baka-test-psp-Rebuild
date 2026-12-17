typedef struct Chunk {u8 *data;s32 size;} Chunk;
typedef struct Obj Obj;
typedef struct VT {void *pad[6];void (*get)(Obj*,s32,s32,Chunk*);void (*put)(Obj*,s32,Chunk*);void (*take)(Obj*,s32,Chunk*);} VT;
struct Obj {VT *vt;};
typedef struct Bits {s32 a;Obj *obj;u32 bits;s32 n;s32 x,y,id;Chunk chunk;s32 left;u8 *ptr;} Bits;
void ahx_split_sj_chunk(Chunk*,s32,Chunk*,Chunk*);
void ahx_bitreader_refill(Bits *p) {
s32 n=(32-p->n)/8;Chunk a,b;s32 left=p->left;u8 *s;u32 v;Chunk *c;
if(left<4){
a=p->chunk;c=&p->chunk;
if(a.size){ahx_split_sj_chunk(&a,a.size-left,&a,&b);p->obj->vt->take(p->obj,0,&a);p->obj->vt->put(p->obj,1,&b);}
p->obj->vt->get(p->obj,1,p->id,c);
p->left=p->chunk.size;left=p->chunk.size;p->ptr=p->chunk.data;
}
n=n<left?n:left;
if(n==3){s=p->ptr;v=p->bits;v=(v<<8)|*s++;v=(v<<8)|*s++;v=(v<<8)|*s++;p->ptr=s;p->bits=v;p->n+=24;p->left=left-3;}else if(n==2){s=p->ptr;v=p->bits;v=(v<<8)|*s++;v=(v<<8)|*s++;p->ptr=s;p->bits=v;p->n+=16;p->left=left-2;}else if(n==1){s=p->ptr;v=p->bits;v=(v<<8)|*s++;p->ptr=s;p->bits=v;p->n+=8;p->left=left-1;}else if(n==4){s=p->ptr;v=p->bits;v=(v<<8)|*s++;v=(v<<8)|*s++;v=(v<<8)|*s++;v=(v<<8)|*s++;p->ptr=s;p->bits=v;p->n+=32;p->left=left-4;}
}