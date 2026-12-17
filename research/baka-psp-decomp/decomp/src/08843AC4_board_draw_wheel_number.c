typedef struct {u8 pad[8];u8 id;u8 a[3];u8 flag;u8 b[7];u8 point[32];f32 pos,scale,alpha;} Draw;
extern u8 board_scene_state[];
extern struct {void *p[3]; f32 (*value)(s32);} D_0893C00C;
extern s16 board_motion_get_pixel_x(void*),board_motion_get_pixel_y(void*);
extern void board_draw_wheel_digit(s16,s16,s32,s32,f32,f32);
void board_draw_wheel_number(void){
Draw *p=(Draw*)(board_scene_state+0xcc);
s32 color;
f32 scale,spacing;
s16 x,y;
if(p->pos<0.0f){
scale=p->scale;
color=-1;
scale=scale+D_0893C00C.value(p->id)*0.3f;
if(p->flag){x=board_motion_get_pixel_x(p->point);y=board_motion_get_pixel_y(p->point);}
else{x=240;y=(s32)p->pos+192;}
if(board_scene_state[25]>=10){
spacing=scale*36.0f;
x=x-((s16)(s32)spacing>>1);
board_draw_wheel_digit(x,y,(board_scene_state[25]/10)&255,color,p->alpha,scale);
board_draw_wheel_digit((s16)(s32)((f32)x+spacing),y,(board_scene_state[25]%10)&255,color,p->alpha,scale);
}else board_draw_wheel_digit(x,y,board_scene_state[25],color,p->alpha,scale);
}
}