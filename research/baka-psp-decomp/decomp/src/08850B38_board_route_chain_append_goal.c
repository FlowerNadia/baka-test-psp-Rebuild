typedef struct{ s32 a,b;f32 x,y;} Entry;
typedef struct{s32 a,b,c,d,e;f32 x,y;s32 f,g,h;} Param;
typedef struct{u8 state,type,kind,count;u16 v;u8 mode,flag;u8 list[5];u8 pad[0x153c-13];Param param;} Obj;
void board_route_chain_append_goal(Obj*p,u8 b){if(p->count<5)p->list[p->count++]=(u8)b;}
void board_tile_scores_clear(Entry*p){s32 i=0;do{p->b=0;p->x=0.f;p->y=0.f;p->a=0;i++;p++;}while(i<64);}
void board_route_chain_begin(Obj*p,u8 a,u8 b,Param*q,u8 c){s32 i;u8*cur; p->state=1;p->type=(u8)a;p->kind=(u8)b;p->count=0;p->v=0;p->mode=(u8)c;p->flag=0;p->param=*q;i=0;cur=(u8*)p;do{i++;cur[8]=255;cur=(u8*)p+i;}while(i<5);}
void board_route_chain_reset(Obj*p){s32 i;u8*cur;p->state=0;p->type=255;p->kind=255;p->count=0;i=0;cur=(u8*)p;do{i++;cur[8]=255;cur=(u8*)p+i;}while(i<5);p->mode=0;p->v=0;p->flag=0;}