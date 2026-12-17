typedef struct{s8 a,b,c,d;} Four;typedef struct{u8 pad[0x2bc];Four status;} Ui;
static inline s32 cv(u32 v){return (s8)v;}
void board_round_event_import_status(Ui*a,Four*b){u8*p=(u8*)b;Four*q=(Four*)((u32)a+0x2bc);s8 x=(s8)p[0],y=(s8)p[1],z=(s8)p[2];u8 w=p[3];q->a=x;q->b=y;q->c=z;q->d=cv(w);}