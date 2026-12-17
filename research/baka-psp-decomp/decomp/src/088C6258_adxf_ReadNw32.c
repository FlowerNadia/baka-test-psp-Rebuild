typedef struct Obj Obj;
typedef struct VT { void *p[3]; void (*release)(Obj*); } VT;
struct Obj { VT *vt; };
typedef struct ADXF { s8 a,state,keep,pending; void *handle; Obj *obj; s32 size,pos,limit,unk,delta; void *ctx; s32 arg; } ADXF;
typedef struct Log { u8 type,end; u16 serial; ADXF *file; s32 sectors; void *buf; } __attribute__((may_alias)) Log;
extern Log D_08B23970[16];
extern struct { u8 pad[8]; u16 serial; } D_08B23A70;
extern s32 D_08B23A90,D_08B23A9C;
extern char D_0894E528[],D_0894E558[],D_0894E584[],D_0894E5AC[],D_0894E5D8[];
extern void adx_lock_type_1(void),adx_unlock_type_1(void),adx_report_error(char*);
extern s32 adxstmf_is_open_or_pending(void*),adxf_is_open_ready_internal(ADXF*),adxf_start_sj_read(ADXF*,s32,Obj*);
extern Obj *sjrbf_create(void*,s32,s32);
extern void adxf_noop(void*,s32);

static inline Log *readlog(s32 end,s32 *next) {
Log *base=D_08B23970;s32 v=D_08B23A90; s32 q=v+((u32)(v>>31)>>28); q=__builtin_allegrex_ins(q,0,0,4);s32 i=v-q;
Log *l=&base[i]; if(!end)D_08B23A70.serial++;
*next=i+1; return l;
}
static inline void log_header(Log*l,u16 serial,s32 end){l->type=4;l->end=end;*(u16 *)((u8 *)l+2)=serial;}
static inline void log_payload(Log*l,ADXF*f,s32 n,void*b){l->file=f;l->sectors=n;l->buf=b;}
static inline void log_read(ADXF*f,s32 n,void*b,s32 end){
s32 next;Log*l=readlog(end,&next);log_header(l,D_08B23A70.serial,end);log_payload(l,f,n,b);D_08B23A90=next;
}
s32 adxf_ReadNw32(ADXF *f,s32 n,void *b) {
s32 a,c,result,bytes; Obj *o;
log_read(f,n,b,0);
if(!f) {adx_report_error(D_0894E5D8);return -3;}
if(n<0){adx_report_error(D_0894E5AC);return -3;}
if(n>0xFFFFF){adx_report_error(D_0894E528);return -3;}
if(!b){adx_report_error(D_0894E584);return -3;}
if(f->state==2) return 0;
adx_lock_type_1(); a=adxstmf_is_open_or_pending(f->handle);c=adxf_is_open_ready_internal(f);adx_unlock_type_1();
if(!(a|c)){f->state=4;return -1;}
adx_lock_type_1();
if(f->obj){adx_report_error(D_0894E558);adx_unlock_type_1();return -1;}
adx_unlock_type_1();
bytes=n<<11;o=sjrbf_create(b,bytes,0);if(!o)return -2;
adx_lock_type_1();f->obj=o;f->ctx=b;f->arg=bytes;
if(D_08B23A9C==1)adxf_noop(b,bytes);
adx_unlock_type_1();
result=adxf_start_sj_read(f,n,f->obj);
if(result<=0) {
adx_lock_type_1();{Obj *p=f->obj;if(__builtin_expect(p!=0,0)){p->vt->release(p);f->obj=0;}}adx_unlock_type_1();
}
f->keep=0;
log_read(f,n,b,1);return result;
}
