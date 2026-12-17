typedef void(*CallbackA2)(void);typedef struct{CallbackA2 slot[8];} CallbackBlockA2;
typedef struct{CallbackBlockA2 active;s32 pending;CallbackBlockA2 next;} CallbacksA2;
extern CallbacksA2 D_08AE7A18;extern s32 D_08AE7ACC;
void cri_cs_enter(s32);void cri_cs_leave(s32);
void cri_service_run_callbacks(void){CallbackA2*p=D_08AE7A18.active.slot;
cri_cs_enter(D_08AE7ACC);
if(D_08AE7A18.pending==1){CallbackA2 c0=D_08AE7A18.next.slot[0];CallbackA2 c1=D_08AE7A18.next.slot[1];CallbackA2 c2=D_08AE7A18.next.slot[2];CallbackA2 c3=D_08AE7A18.next.slot[3];CallbackA2 c4=D_08AE7A18.next.slot[4];CallbackA2 c5=D_08AE7A18.next.slot[5];CallbackA2 c6=D_08AE7A18.next.slot[6];CallbackA2 c7=D_08AE7A18.next.slot[7];((volatile CallbacksA2*)&D_08AE7A18)->active.slot[0]=c0;((volatile CallbacksA2*)&D_08AE7A18)->pending=0;((volatile CallbacksA2*)&D_08AE7A18)->active.slot[1]=c1;((volatile CallbacksA2*)&D_08AE7A18)->active.slot[2]=c2;((volatile CallbacksA2*)&D_08AE7A18)->active.slot[3]=c3;((volatile CallbacksA2*)&D_08AE7A18)->active.slot[4]=c4;((volatile CallbacksA2*)&D_08AE7A18)->active.slot[5]=c5;((volatile CallbacksA2*)&D_08AE7A18)->active.slot[6]=c6;((volatile CallbacksA2*)&D_08AE7A18)->active.slot[7]=c7;}
cri_cs_leave(D_08AE7ACC);
if(*p)(*p)();p++;
if(*p)(*p)();p++;
if(*p)(*p)();p++;
if(*p)(*p)();p++;
if(*p)(*p)();p++;
if(*p)(*p)();p++;
if(*p)(*p)();p++;
if(*p)(*p)();p++;
}