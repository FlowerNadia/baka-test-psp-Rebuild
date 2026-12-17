typedef struct{u8 pad[0x60];void(*cb)(s32,s32,s32,s32);} CallbackObj;
typedef struct{CallbackObj*p;u8 pad[12];} CallbackSlot;
extern CallbackSlot D_08ADAE7C[];
void cvfs_broadcast_command_500(void){s32 i;CallbackSlot*p=D_08ADAE7C;i=0;again:{if(p->p&&p->p->cb)p->p->cb(0,500,0,0);p++;if(p->p&&p->p->cb)p->p->cb(0,500,0,0);p++;if(p->p&&p->p->cb)p->p->cb(0,500,0,0);p++;if(p->p&&p->p->cb)p->p->cb(0,500,0,0);i+=4;p++;}if(i<32)goto again;}