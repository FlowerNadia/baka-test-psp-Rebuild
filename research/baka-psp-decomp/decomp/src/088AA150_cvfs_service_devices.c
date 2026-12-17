typedef struct {void (*call)(void);} Callback;
typedef struct {Callback *callback;u32 pad[3];} Entry;
extern Entry D_08ADAE7C[];
void cvfs_service_devices(void){s32 i;Entry *p=D_08ADAE7C;for(i=0;i<32;i++){
if(p->callback && p->callback->call)p->callback->call();
p++;
if(p->callback && p->callback->call)p->callback->call();
p++;
if(p->callback && p->callback->call)p->callback->call();
p++;
if(p->callback && p->callback->call)p->callback->call();
p++;
if(p->callback && p->callback->call)p->callback->call();
p++;
if(p->callback && p->callback->call)p->callback->call();
p++;
if(p->callback && p->callback->call)p->callback->call();
p++;
if(p->callback && p->callback->call)p->callback->call();
p++;
i+=7;
}}