typedef struct {u8 z,state,a,b,c,d;s16 x,alpha,beta;u8 pad[4];u8 active;} UI4;
void cursor_step_wrap(void*,s32,s32,s32);extern s32 (*pad_api[])(s32);extern s32 (*D_0893C00C[])(void*,s32,s32);
void board_minimap_update(UI4*p){s32 t,r,n;u8 state;
cursor_step_wrap(&p->a,1,60,1);
t=p->d+1;p->d=t;if((u8)t>=60){t=p->c+2;p->c=t;if((u8)t>=64){p->c=0;p->d=0;}}
state=p->state;switch((s32)state){
case 0:if(p->b==1 && (pad_api[4](0)&1)){u8 v=1;if(p->alpha==255)v=2;p->state=v;}break;
case 1:r=D_0893C00C[18](&p->alpha,24,255);n=255-p->alpha;if(r){p->state=0;p->active=0;}p->beta=n;break;
case 2:r=D_0893C00C[19](&p->alpha,24,0);n=255-p->alpha;if(r){p->state=0;p->active=1;}p->beta=n;break;
}}