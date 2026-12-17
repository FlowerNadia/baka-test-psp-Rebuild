s32 vec3_is_zero(const u32 *p){u32 a=p[0]|p[1]|p[2];a=__builtin_allegrex_ins(a,0,31,1);return a==0;}
typedef struct {u8 pad[0x92];u8 a,b;u8 p94[5];u8 c;u8 p9a[2];u8 d;u8 p9d[3];s16 arr[5];s16 e,f,g;f32 x,y;} Reset;
extern Reset setup_scene_state;
void setup_reset_stage_scroll(void){s32 i=0;Reset*p=&setup_scene_state;do{p->arr[0]=0;i++;p=(Reset*)((u8*)p+2);}while(i<5);setup_scene_state.e=0;setup_scene_state.x=.74f;setup_scene_state.f=0;setup_scene_state.y=1.f;setup_scene_state.g=0;setup_scene_state.a=0;setup_scene_state.b=0;setup_scene_state.c=0;setup_scene_state.d=0;}
u8 setup_wrap_stage_index(u8 a,s8 b,u8 c){s32 sum=a+b;u8 r;if((s8)a+b<0){return sum+c;}else{if(sum>=c)c=sum-c;else c=sum;}return c;}
void setup_step_digit_cursor(u8*p,s8 b,u8 c,u8 d){s32 x;u8 r;if(p){if(b>0){x=*p+b;if(x>=c)r=x-c;else r=x;*p=r;}else if(b<0){x=*p+b;if(x<d)r=x+c;else r=x;*p=r;}}}