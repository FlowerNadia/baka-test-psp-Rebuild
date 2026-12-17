typedef struct {u8 pad[0xb0];s32 a,b,c,d;} Obj;
void acssvr_set_update_hooks(Obj *p,s32 a,s32 b,s32 c,s32 d){p->a=a;p->b=b;p->c=c;p->d=d;}