typedef struct BufDC {void *data;s32 count;} BufDC;
typedef struct ObjDC ObjDC;
typedef struct {void *pad[6];void (*get)(ObjDC*,s32,s32,BufDC*);void (*put)(ObjDC*,s32,BufDC*);void (*commit)(ObjDC*,s32,BufDC*);} VDC;
struct ObjDC {VDC *vt;};
typedef struct {u8 pad[2];s8 count;u8 pad3[9];ObjDC *objects[39];s32 remaining;} StateDC;
void memset(void*,s32,s32);
void adxsjd_queue_silence(StateDC *p){
BufDC b;
ObjDC **q;
s32 i=0,n=p->remaining*2,half;
if(p->count>0){q=p->objects;do{(*q)->vt->get((*q),0,0x7fffffff,&b);n=n<b.count?n:b.count;(*q)->vt->put((*q),0,&b);q++;i++;}while(i<p->count);}
half=n/2;n=half*2;
if(n>0){i=0;if(p->count>0){q=p->objects;do{(*q)->vt->get((*q),0,n,&b);memset(b.data,0,n);(*q)->vt->commit((*q),1,&b);q++;i++;}while(i<p->count);}p->remaining-=half;}
}