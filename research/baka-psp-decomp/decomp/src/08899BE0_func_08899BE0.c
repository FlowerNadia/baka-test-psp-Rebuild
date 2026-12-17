extern s32 adx_log_mode;
void libc_vsprintf(void *,s32,s32 *);void libc_printf(void *);
void adx_log_unless_mode_two(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g,s32 h){char buf[128];s32 args[7];args[0]=b;args[1]=c;args[2]=d;args[3]=e;args[4]=f;args[5]=g;args[6]=h;if(adx_log_mode!=2){libc_vsprintf(buf,a,args);libc_printf(buf);}}
typedef struct StreamLocal StreamLocal;
typedef struct {void *pad[5];void (*reset)(void *);} StreamVtableLocal;
typedef struct {StreamVtableLocal *vtable;} StreamObjectLocal;
struct StreamLocal {u8 pad0[2];u8 state;u8 pad3[13];s32 field10;StreamObjectLocal *obj;u8 pad18[38];s16 sector;u8 pad40[84];volatile s32 decoder;};
extern void adx_enter_noop(void),adx_leave_noop(void),adx_lock_type_1(void),adx_unlock_type_1(void);
extern void adx_report_error(char *);extern char D_08949D18[],D_08949CE8[];
extern void lsc_set_seamless_loop(s32,s32),adxt_stop_decoder_output(StreamLocal *),adxt_start_decoder_sj(StreamLocal *,s32),lsc_set_min_buffer_bytes(s32,s32),lsc_start(s32),adxt_set_zero_skip(StreamLocal *,s32);
void adxt_SetSeamlessLp(StreamLocal *p,int v){adx_enter_noop();if(!p){adx_report_error(D_08949D18);}else{lsc_set_seamless_loop(p->decoder,v);}adx_leave_noop();}
void adxt_start_queue_internal(StreamLocal *p){s32 d=p->decoder;if(p){adxt_stop_decoder_output(p);adx_lock_type_1();p->state=4;adxt_start_decoder_sj(p,p->field10);p->obj->vtable->reset(p->obj);lsc_set_min_buffer_bytes(d,p->sector<<11);adx_unlock_type_1();lsc_start(d);adxt_set_zero_skip(p,1);}else adx_report_error(D_08949CE8);}
void adxt_start_queue(StreamLocal *p){s32 d;adx_enter_noop();d=p->decoder;if(p){adxt_stop_decoder_output(p);adx_lock_type_1();p->state=4;adxt_start_decoder_sj(p,p->field10);p->obj->vtable->reset(p->obj);lsc_set_min_buffer_bytes(d,p->sector<<11);adx_unlock_type_1();lsc_start(d);adxt_set_zero_skip(p,1);}else adx_report_error(D_08949CE8);adx_leave_noop();}

typedef void (*CallbackLocal)(void);
typedef struct JobLocal {s32 a,b,c;s16 type,index;s32 x,pad14,y;struct JobLocal *self;CallbackLocal callbacks[4];u8 pad30[36];void *owner;} JobLocal;
typedef struct ManagerLocal {u8 pad0[56];s32 state;CallbackLocal callback;u8 pad40[408];s32 current,count;JobLocal *first;JobLocal jobs[3];} ManagerLocal;
extern void stdio_flush_context(void),stdio_fd_read(void),stdio_fd_write(void),stdio_fd_seek(void),stdio_fd_close(void);
void stdio_init_fd_stream(JobLocal *p,s16 a,s16 b,void *owner){p->a=0;p->b=0;p->c=0;p->type=a;p->index=b;p->x=0;p->y=0;p->self=p;p->callbacks[0]=stdio_fd_read;p->callbacks[1]=stdio_fd_write;p->callbacks[2]=stdio_fd_seek;p->callbacks[3]=stdio_fd_close;p->owner=owner;}
extern void *libc_malloc_r(s32,s32);
extern void *memset(void *,s32,s32);
void stdio_init_standard_streams(ManagerLocal *p){p->callback=stdio_flush_context;p->state=1;stdio_init_fd_stream(&p->jobs[0],4,0,p);stdio_init_fd_stream(&p->jobs[1],9,1,p);stdio_init_fd_stream(&p->jobs[2],10,2,p);p->current=0;p->count=3;p->first=&p->jobs[0];}
typedef struct {s32 used,count;void *data;} PoolHeaderLocal;
void *func_08899BE0(s32 heap,s32 n){s32 saves[2];PoolHeaderLocal *p;s32 bytes,count;saves[1]=n;n*=88;saves[0]=n;p=libc_malloc_r(heap,n+12);bytes=saves[0];count=saves[1];if(p){void *data;p->used=0;data=p+1;p->count=count;p->data=data;memset(data,0,bytes);return p;}return 0;}