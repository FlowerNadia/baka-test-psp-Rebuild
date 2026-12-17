typedef struct {void*pad[5];void(*destroy)(void*);} Ops99;
typedef struct {Ops99 *ops;void *obj;} Slot99;
extern s32 D_08ADAD34;extern Slot99 D_08ADAD3C[40];extern u8 D_08ADAE7C[];extern volatile u8 D_08ADB07C[];
extern void *memset(void*,s32,s32);
void cvfs_finish(void){s32 i;Slot99 *p;
if(--D_08ADAD34==0){i=0;p=D_08ADAD3C;loop:{if(p->ops)p->ops->destroy(p->obj);p++;if(p->ops)p->ops->destroy(p->obj);p++;if(p->ops)p->ops->destroy(p->obj);p++;if(p->ops)p->ops->destroy(p->obj);p++;if(p->ops)p->ops->destroy(p->obj);p++;}i+=5;if(i<40)goto loop;
memset(D_08ADAD3C,0,320);memset(D_08ADAE7C,0,512);
D_08ADB07C[8]=0;D_08ADB07C[0]=0;D_08ADB07C[1]=0;D_08ADB07C[2]=0;D_08ADB07C[3]=0;D_08ADB07C[4]=0;D_08ADB07C[5]=0;D_08ADB07C[6]=0;D_08ADB07C[7]=0;
}}