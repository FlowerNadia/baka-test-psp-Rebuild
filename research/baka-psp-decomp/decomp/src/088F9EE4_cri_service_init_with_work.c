typedef struct {s32 model;volatile s32 drive;} Config;
typedef struct {u8 a[0x20];s32 x20;u8 b[0x20];void *handle;void * volatile work;u8 buf[0x48];volatile s32 mode;void * volatile timer;u8 c[8];f32 rate;s32 xA8,drive,model;} Manager;
typedef struct {void (*init)(void);s32 x4;void (*read)(void);void *readarg;void (*write)(void);void *writearg;char * volatile name;s32 pad[4];s32 stack;} Desc;
extern Manager D_08AE7A18;extern s32 D_08AE7A14;extern char D_08954854[],D_08954868[],D_089548B0[];const f32 D_08957270=60.0f;
extern void cri_service_worker_poll(void),cri_service_wait_event(void),cri_service_signal_event(void),cri_service_wait_interval(void),cri_service_timer_wake_noop(void),cri_service_wait_vblank(void),cri_service_vblank_wake_noop(void);
extern void cri_zero_memory(void*,s32),cri_report_error(s32,char*),cri_worker_set_priority(void*,s32),cri_service_shutdown(void),cri_service_init_lock(void);
extern void *cri_cond_create(void*,s32),*cri_system_time_ms(void),*cri_worker_create(s32,s32,Desc*);
void cri_service_init_with_work(Config *cfg,s32 a,s32 b){Desc d;void *h,*w;s32 drive;f32 rate;Manager *m=&D_08AE7A18;
if(D_08AE7A14){if(m->model!=cfg->model){cri_report_error(0,D_08954868);return;}
if(!m->model){if(m->drive!=cfg->drive){cri_report_error(0,D_089548B0);return;}}
D_08AE7A14++;return;}
cri_service_init_lock();cri_zero_memory(m,0xB4);m->x20=0;m->model=cfg->model;
if(!cfg->model){cri_zero_memory(&d,0x30);drive=cfg->drive;d.name=D_08954854;d.init=cri_service_worker_poll;
if(drive==1){m->mode=0x11;m->rate=D_08957270;m->timer=cri_system_time_ms();drive=cfg->drive;d.read=cri_service_wait_interval;d.write=cri_service_timer_wake_noop;d.readarg=m;d.writearg=0;}
else if(drive==0){w=cri_cond_create(m->buf,0x48);m->work=w;drive=cfg->drive;d.read=cri_service_wait_event;d.write=cri_service_signal_event;d.readarg=w;d.writearg=w;}
else if(drive==2){d.read=cri_service_wait_vblank;d.write=cri_service_vblank_wake_noop;d.readarg=m;d.writearg=m;}
d.stack=0x2000;m->drive=drive;m->xA8=0;h=cri_worker_create(a,b,&d);m->handle=h;if(__builtin_expect(!h,1)){cri_service_shutdown();return;}cri_worker_set_priority(h,0x16);}
D_08AE7A14++;}