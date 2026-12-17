typedef struct CB CB;typedef struct VT {void*f[3];void(*destroy)(CB*);}VT;struct CB {VT*vt;};
typedef struct Adxf {s8 a,state,flag,pad;void*stm;CB*cb;s32 c,pos,x14,x18,delta,x20,x24;} Adxf;
typedef struct Log {u8 kind,phase;u16 seq;s32 obj;s32 a,b;} Log;
typedef struct Hdr {u8 pad[10];u16 seq;} Hdr;
extern Log D_08B23970[16];extern u16 D_08B23A70[];extern s32 D_08B23A90,D_08B23A9C;
extern char D_0894E0B0[],D_0894E0DC[];void adxstmf_stop_sync(void*);void adx_lock_type_1(void);s32 adxstmf_get_sector_position(void*);void adx_unlock_type_1(void);void adx_report_error(char*);void adxf_noop(s32,s32);
static inline void log_event(s32 a,s32 b,s32 c,s32 d,s32 e){
s32 v=D_08B23A90;s32 q=v+((u32)(v>>31)>>28);s32 n;Log*p;Log*base=D_08B23970;
q &= ~15u;n=v-q;p=&base[n];D_08B23A90=n;
if(b==0)D_08B23A70[a]++;
p->kind=a;p->phase=b;p->seq=D_08B23A70[a];p->obj=c;p->a=d;p->b=e;D_08B23A90++;
}
s32 adxf_Stop(Adxf*p) {
log_event(5,0,(s32)p,-1,-1);
if(!p){adx_report_error(D_0894E0DC);return -3;}
if(p->state==1)return p->pos;
if(p->state==3){p->state=1;return p->pos;}
if(!p->stm){adx_report_error(D_0894E0B0);return -1;}
adxstmf_stop_sync(p->stm);adx_lock_type_1();p->delta=adxstmf_get_sector_position(p->stm)-p->pos;
if(p->cb){if(!p->flag){CB*cb;if(D_08B23A9C==1)adxf_noop(p->x20,p->x24);cb=p->cb;p->cb=0;cb->vt->destroy(cb);}}
p->state=1;adx_unlock_type_1();
log_event(5,1,(s32)p,-1,-1);
return p->pos;
}
