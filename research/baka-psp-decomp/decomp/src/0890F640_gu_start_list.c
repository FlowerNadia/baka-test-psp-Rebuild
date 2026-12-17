typedef struct CmdList {u32 unused,start,cur,arg;u8 pad[0x9c-0x10];u32 saved[3];u8 rest[0xf8-0xa8];s32 parent;} CmdList;
typedef struct {s32 active,setup,p8,head;u32 pad10[2];s32 listId;u32 p1c,context,mode,fbwidth,fbaddr;u32 pad30[3];u32 val3c,val40,p44;CmdList*current;CmdList list[5];} GeState;
extern GeState D_08AE9C40;extern s32 D_08AE9C38;extern char D_089567C0[],D_089567D0[];extern f32 D_08956810;
s32 sceKernelCpuSuspendIntr(void);void sceKernelCpuResumeIntr(s32);s32 sceGeListEnQueue(u32,u32,u32,void*);
void sceGuSetDither(void*);void gu_set_patch_division(s32,s32);void gu_set_color_material(s32);void sceGuSpecular(f32);void sceGuTexScale(f32,f32);
static inline void save_fb(u32 a,u32 b,u32 d){CmdList *c=D_08AE9C40.current;c->saved[0]=a;c->saved[1]=b;c->saved[2]=d;}
static inline void emit(u32*cursor,u32 a,u32 b,u32 c){u32*out=(u32*)*cursor;*out++=a;*cursor=(u32)(out+2);out[1]=c;out[0]=b;}
s32 gu_start_list(s32 id,u32 addr,u32 arg){s32 intr,r;CmdList*c;u32 ptr,*out;
if(!D_08AE9C40.active){D_08AE9C40.current=0;return 0x80000001;}
intr=sceKernelCpuSuspendIntr();
if(D_08AE9C40.list[id].parent>=0){sceKernelCpuResumeIntr(intr);D_08AE9C40.current=0;return 0x80000021;}
D_08AE9C40.list[id].parent=D_08AE9C40.head;D_08AE9C40.current=&D_08AE9C40.list[id];D_08AE9C40.head=id;sceKernelCpuResumeIntr(intr);
if((u32)(id-3)<2){c=D_08AE9C40.current;ptr=__builtin_allegrex_ext(addr,0,29);c->start=ptr;c->cur=ptr;c->arg=arg;}
else{c=D_08AE9C40.current;intr=__builtin_allegrex_ins(0x40000000,addr,0,29);c->start=intr;c->cur=intr;c->arg=arg;if(!__builtin_allegrex_ext(addr,30,1)){intr=sceKernelCpuSuspendIntr();__builtin_allegrex_cache(0x1b,(void*)addr);for(;;){out=(u32*)D_08AE9C40.current->cur;if(!((u32)out&63))break;D_08AE9C40.current->cur=(u32)(out+1);*out=0;}sceKernelCpuResumeIntr(intr);}}
if(!D_08AE9C40.head){D_08AE9C38=0;r=sceGeListEnQueue(D_08AE9C40.current->start,D_08AE9C40.current->cur,D_08AE9C40.context,D_089567C0);if(r<0)return r;D_08AE9C40.listId=r;}
if(!D_08AE9C40.setup){f32 f;sceGuSetDither(D_089567D0);gu_set_patch_division(16,16);gu_set_color_material(7);f=D_08956810;sceGuSpecular(f);sceGuTexScale(f,f);D_08AE9C40.setup=1;}
if(!D_08AE9C40.head&&D_08AE9C40.fbwidth){save_fb(D_08AE9C40.mode,D_08AE9C40.val3c,D_08AE9C40.val40);c=D_08AE9C40.current;ptr=D_08AE9C40.fbaddr;{u32 high=(__builtin_allegrex_ext(ptr,24,4)<<16)|0x9d000000;u32 mode=D_08AE9C40.mode|0xd2000000;emit(&c->cur,mode,high|D_08AE9C40.fbwidth,__builtin_allegrex_ins(ptr,0,24,8)|0x9c000000);}}
return 0;}