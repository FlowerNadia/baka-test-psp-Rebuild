typedef struct {u32 **base,*size;u32 *cursor,*end;s32 kind;u32 flags;s32 field18;u8 padding1C[0x24];u32 field40;u8 padding44[8];u32 field4C;u8 padding50[0x7C];s32 fieldCC;void *fieldD0;u8 tail[0x4C];} CmdInit;
extern CmdInit gmo_command_context;extern u8 D_08956E20[];
extern void memset(void*,s32,s32);
static inline volatile CmdInit *vp(CmdInit *p){return p;}
static inline void default_init(volatile CmdInit*p,s32 kind,u32*end,volatile CmdInit*range){((CmdInit*)p)->kind=kind;p->fieldD0=D_08956E20;range->end=end;p->flags=0xFFFF;p->field40=0xFCFF;p->field4C=0x80000000U;p->fieldCC=-1;p->field18=-1;}
void gmo_begin_command_list(u32**b,u32*n,s32 kind){
    u32 *end;
    volatile CmdInit *r;
    memset(&gmo_command_context,0,0x120);
    gmo_command_context.size=n;
    gmo_command_context.base=b;
    gmo_command_context.cursor=*b;
    r=vp(&gmo_command_context);
    if(n){u32 x=*n;x=__builtin_allegrex_ins(x,0,0,2);end=(u32*)((u8*)*b+x);}
    else end=(u32*)-4;
    default_init(vp(&gmo_command_context),kind,end,r);
}
