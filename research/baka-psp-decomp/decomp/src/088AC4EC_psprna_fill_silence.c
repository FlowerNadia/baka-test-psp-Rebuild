typedef struct Stream Stream;
typedef struct {void (*pad[6])(void);void(*get)(Stream*,s32,s32,void*);void(*other)(void);void(*put)(Stream*,s32,void*);} StreamVtable;
struct Stream{StreamVtable *vt;};
typedef struct {s32 a,b;Stream *streams[3];s32 progress,active,limit;u8 pad20[12];s8 mode,count;u8 pad2e[2];union{u16 edge;u8 bytes[2];} trigger;} Filter;
extern void memset(void*,s32,s32);
void psprna_fill_silence(Filter*p){
struct{void*data;s32 size;}buf;
s32 i;Stream **cursor;
if(p->mode==1 && p->trigger.edge==1){p->active=1;p->progress=0;}
p->trigger.bytes[0]=p->trigger.bytes[1];
if(p->active==1){
i=0;if(p->count>0){cursor=p->streams;do{Stream*s=*cursor;s->vt->get(s,0,0x7FFFFFFF,&buf);memset(buf.data,0,buf.size);s=*cursor;s->vt->put(s,1,&buf);i++;cursor++;}while(i<p->count);}
p->progress+=buf.size;if(p->progress>=p->limit)p->active=0;
}}