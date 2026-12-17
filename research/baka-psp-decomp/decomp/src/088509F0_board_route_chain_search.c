typedef struct {u8 active,x,y,count;u16 sum;u8 first;s8 done;u8 ids[8];u8 work[0x152c];u8 extra[1];} Chain;
extern void board_scored_path_begin(void*,u8,u8,u8,u8,void*);
extern s32 board_path_search(void*),board_path_get_distance(void*);
extern u8 board_path_get_goal_predecessor(void*);
s32 board_route_chain_search(Chain *a){
s32 i;u8 x=0,y=0;u8 *work=0,*extra;Chain *p=0;u16 sum;
if(!a->active || (s32)a->count<=0)return 0;
x=a->x;i=0;y=a->y;
if(i<(s32)a->count){
extra=a->extra;work=a->work;
do{
p=(Chain*)((u8*)a+i);
if(i==0)board_scored_path_begin(work,x,p->ids[0],y,a->first,extra);
else board_scored_path_begin(work,x,p->ids[0],y,0,extra);
if(!board_path_search(work))return 0;
x=p->ids[0];y=board_path_get_goal_predecessor(work);
sum=a->sum;a->sum=sum+board_path_get_distance(work);
i++;work+=0x43c;
}while(i<(s32)a->count);
}
a->done=1;return 1;
}