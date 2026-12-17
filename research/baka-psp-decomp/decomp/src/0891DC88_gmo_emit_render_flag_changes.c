typedef struct {u32 z[2];u32 *p;u32 end;u32 z10;u32 flags;u32 mask;u32 z1c[6];u32 disable,a,b,value,x,y; s32 old;} GPUState;
extern GPUState gmo_command_context;
#define P (*pp)
void gmo_emit_render_flag_changes(void){
GPUState *st=&gmo_command_context;u32 **pp;
u32 n=~st->disable;u32 a=st->a&n;
u32 v=st->value;u32 x=st->x;u32 b=st->b&n;u32 y=st->y;
s32 old;
u32 d;
x&=a; v=(v&~a)|x;
y&=b; v=(v&~b)|y;
old=st->old;
st->old=v;
d=old>=0 ? (old^v):~0U;d &=st->mask;
if(d){pp=&st->p;
if(st->end<(u32)(P+11)){st->end=0;return;}
if(d&1){u32 *p=P;u32 cmd=(((v>>0)&1)|0x17000000);*p=cmd;p++;P=p;}
if(d&2){u32 *p=P;u32 cmd=((__builtin_allegrex_ext(v,1,1))|0x1f000000);*p=cmd;p++;P=p;}
if(d&4){u32 *p=P;u32 cmd=((__builtin_allegrex_ext(v,2,1))|0x1e000000);*p=cmd;p++;P=p;}
if(d&8){u32 *p=P;u32 cmd=((__builtin_allegrex_ext(v,3,1))|0x1d000000);*p=cmd;p++;P=p;}
if(d&16){u32 *p=P;u32 cmd=((__builtin_allegrex_ext(v,4,1))|0x23000000);*p=cmd;p++;P=p;}
if(d&32){u32 *p=P;u32 cmd=((__builtin_allegrex_ext(v^0x20,5,1))|0xe7000000);*p=cmd;p++;P=p;}
if(d&64){u32 *p=P;u32 cmd=((__builtin_allegrex_ext(v,6,1))|0x22000000);*p=cmd;p++;P=p;}
if(d&128){u32 *p=P;u32 q=(v&0x80)?0:255;u32 cmd=q|0xe9000000;*p=cmd;p++;P=p;}
if(d&256){u32 *p=P;u32 cmd=((__builtin_allegrex_ext(v,8,1))|0x9b000000);*p=cmd;p++;P=p;}
if(d&0x200){u32 x=v&0x200;u32 q=x!=0;u32 *p=P;*p=q|0x51000000;p++;q=x==0;*p=q|0x38000000;P=p+1;}
if(d&0x400000){u32 q=(((v>>22)^1)&1);u32 *p=P;*p=q|0x5e000000;p++;P=p;}
if(d&0x1000000)gmo_command_context.flags|=0x1000;
}}