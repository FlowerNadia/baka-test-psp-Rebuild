extern u8 dialogue_script_state[];
extern void memset(s32,s32,s32);extern void dialogue_flush_page(s32,s32,s32);
void dialogue_clear_page(s32 a,u8 b){memset(a,0,0x4800);dialogue_script_state[0xc65]=0;dialogue_script_state[0xc64]=0;dialogue_flush_page(a,0,b);}
typedef struct{u8 pad[0x2fc];u8 a,b;s16 c,d,e,f,g;s32 h,j,k,l,m;} Obj;
void dialogue_init_labels(void){Obj *p=(Obj*)dialogue_script_state; s32 i=0,n;do{p->a=0;p->b=0;p->c=0;p->d=0;p->e=0;p->f=2;p->g=6;p->j=0x1200;i++;p=(Obj*)((u8*)p+0x1c);}while(i<10);((Obj*)dialogue_script_state)->h=0;((Obj*)dialogue_script_state)->k=*(s32*)(dialogue_script_state+0xc9c);p=(Obj*)dialogue_script_state;i=0;n=0x10000;do{((struct Tail {u8 pad[0x324];s32 value;}*)p)->value=n;i++;p=(Obj*)((u8*)p+0x1c);n+=0x8000;}while(i<9);}