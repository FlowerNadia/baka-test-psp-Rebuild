typedef struct Obj2 {s8 active,state;u8 pad[2];void *handle;u32 rest[11];} Obj2;
typedef struct {s8 type,flag;u16 serial;Obj2 *obj;s32 a,b;} Log2;
typedef struct {u8 p[6];u16 serial;u8 rest[24];} State2;
extern Log2 D_08B23970[16];extern State2 D_08B23A70;extern s32 D_08B23A90;
void adxf_wait_for_open(Obj2*);void adxf_Stop(Obj2*);void adxstmf_close_sync(void*);void adxstmf_destroy(void*);
static inline void logger(s32 type,s32 flag,Obj2 *obj,s32 a,s32 b) {s32 n=D_08B23A90;u32 q=n+((u32)(n>>31)>>28);q &= ~15U;s32 ix=n-q;Log2*r=&D_08B23970[ix];D_08B23A90=ix;if(flag==0)D_08B23A70.serial++;if(flag){*(volatile s8*)&r->type=type;}else r->type=type;r->flag=flag;r->serial=D_08B23A70.serial;if(flag){*(Obj2*volatile*)&r->obj=obj;}else r->obj=obj;r->a=a;r->b=b;D_08B23A90++; }
void adxf_close_internal(Obj2*p){void*h;logger(3,0,p,-1,-1);if(p){adxf_wait_for_open(p);if(p->state==2)adxf_Stop(p);h=p->handle;if(__builtin_expect(h!=0,0)){p->active=0;p->handle=0;adxstmf_close_sync(h);adxstmf_destroy(h);}p->active=0;__builtin_memset(p,0,52);logger(3,1,p,-1,-1);}}
