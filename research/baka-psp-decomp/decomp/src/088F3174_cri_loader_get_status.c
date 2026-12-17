extern char D_08953B8C[];
typedef struct {char pad[0x9c];s32 state;char padA0[0x19];s8 flag;} Obj;
extern void cri_report_error_code(s32,char*,s32);
s32 cri_loader_get_status(Obj*p,s32*out){s32 local; s32 r; s32 t;if(!out)out=&local;*out=3;switch(p==0){case 1:cri_report_error_code(0,D_08953B8C,-2);r=-2;break;default:{r=0;t=p->state;if((u32)(t-2)<2)t=p->flag?0:t;*out=t;break;}}return r;}
