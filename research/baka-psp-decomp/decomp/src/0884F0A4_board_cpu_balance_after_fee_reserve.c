typedef struct{u32 a,b,c,d,e;f32 f,g;u32 h,i,j;}Data;
typedef struct{u8 state,flag,kind,pad;Data data;}Obj;
extern void board_player_reset(void*);
void board_cpu_prediction_reset(Obj*p){p->state=0;p->flag=255;board_player_reset(&p->data);}
void board_cpu_prediction_init(Obj*p,Data*q,u8 n){board_cpu_prediction_reset(p);p->state=n;p->data=*q;}
extern u8 board_cpu_route_plan[];
extern void board_cpu_build_route_candidates(void*,u8,u8,Data*,u8),board_cpu_rank_routes(void*),board_cpu_route_worker_exit(void);
s32 board_cpu_route_worker_main(s32 unused,Obj*p){Data d=p->data;board_cpu_build_route_candidates(board_cpu_route_plan,((u8*)&d)[5],((u8*)&d)[6],&d,p->kind);board_cpu_rank_routes(board_cpu_route_plan);board_cpu_route_worker_exit();return 0;}
extern s32 board_cpu_mean_opponent_fee(void);
s32 board_cpu_balance_after_fee_reserve(s32*p){s32 n=board_cpu_mean_opponent_fee();return *p-n*3;}