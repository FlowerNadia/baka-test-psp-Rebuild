typedef struct ParamB734 {s32 a,b,c,d,e;f32 x,y;s32 f,g,h;} ParamB734;
typedef struct StateB734 {s8 a,b,state;char rest[53];} StateB734;
typedef struct RequestB734 {u8 id,pad,mode,flag;ParamB734 param;} RequestB734;
extern StateB734 board_cpu_state;
extern RequestB734 board_cpu_route_request;
extern s32 board_thread_start(s32,void*,s32);
extern s32 board_thread_is_finished(s32);
extern s32 board_cpu_get_route_result(void);
s32 board_cpu_route_request_tick(ParamB734 *p,u8 mode){
 switch(board_cpu_state.state){
 case 0:
 board_cpu_route_request.id=((u8*)p)[5];
 board_cpu_route_request.mode=mode;
 board_cpu_route_request.param=*p;
 board_cpu_route_request.flag=0;
 board_cpu_state.state++;
 break;
 case 1:if(board_thread_start(0,&board_cpu_route_request,0x2c))board_cpu_state.state++;break;
 case 2:if(board_thread_is_finished(0))board_cpu_state.state++;break;
 case 3:board_cpu_state.b=0;board_cpu_state.state=0;return board_cpu_get_route_result();
 }
 return -1;
}