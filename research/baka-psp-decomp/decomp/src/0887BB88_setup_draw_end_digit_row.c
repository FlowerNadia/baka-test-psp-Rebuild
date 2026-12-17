extern void sprite_set_active_resource(s32);
extern void sprite_draw_id_at(u16,s32,s32,s32,u32);
extern void sprite_draw_id_uv_offset_at(s32,s32,s32,s32,s32,u32);
extern void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,u32);
extern void texture_bind_with_offsets(void*,s32,s32);
extern void setup_reset_digit_arrows(void);
extern void ui_counter_step_wrap_or_bounce(void*);
typedef struct {u8 pad[3];u8 flag;u8 p[0x613];u8 timer,left,right;u8 p2[10];s32 offset;u8 p3[16];u32 alpha;} UI;
extern UI setup_scene_state;
extern struct {u8 p[0x650];u8 *ptr;} sprite_resource_table;
extern u8 D_00FFFFFF[];
void setup_draw_end_digit_row(s16 x0,s16 y0,u16 id,u8 mode,u8 count,u8 selected,u8 *items,u32 color){
s32 x=x0,y=y0; s32 m=mode,n=count,sel=selected,i,a,b; s16 yy,tx,ty,ti;u32 alpha;
if(id<156 && m<3 && n && items){
alpha=color&0xff000000;
if(alpha){
if(m!=2){
sprite_draw_horizontal_strip_at(139,(u16)x,(u16)y,216,65535,color);
if(m==0 && setup_scene_state.flag==0 && setup_scene_state.alpha){
u32 v=(((alpha>>24)*setup_scene_state.alpha)/255U)&255;
sprite_draw_horizontal_strip_at(139,(u16)x,(u16)y,216,65535,(v<<24)|(color&(u32)D_00FFFFFF));
}}
{s32 ax=x+6,ai=m*3+130;ti=ai;tx=ax;ty=y+6;sprite_draw_horizontal_strip_at(ti&65535,tx&65535,ty&65535,50,65535,color);}
tx=x+12;yy=y+10;sprite_draw_id_at(id,tx,yy,65535,color);
ti=m*3+112;tx=x+80;ty=y+4;sprite_draw_horizontal_strip_at(ti&65535,tx&65535,ty&65535,132,65535,color);
sprite_set_active_resource(101);
texture_bind_with_offsets(sprite_resource_table.ptr+12,0,0);
x=(s16)(x-n*6+150);y=yy;
if(m!=2){
for(i=n-1;i>=0;i--){
sprite_draw_id_uv_offset_at(144,items[i]*12,x,y,65535,color);
if(m==0 && i==sel){
sprite_draw_id_at(107,(s16)(x-2),(s16)(y-2),65535,color);
a=110;if(setup_scene_state.left)a=108;
b=111;if(setup_scene_state.right)b=109;
if(setup_scene_state.left || setup_scene_state.right){
s32 t=setup_scene_state.timer+1;setup_scene_state.timer=t;t&=255;
if(t>=30)setup_reset_digit_arrows();
}
ui_counter_step_wrap_or_bounce(&setup_scene_state.offset);
{ s16 d=setup_scene_state.offset;
sprite_draw_id_at(a,(s16)x,(s16)(y-d-12),65535,color);
sprite_draw_id_at(b,(s16)x,(s16)(y+d+20),65535,color);
}
}
x=(s16)(x+14);
}}}}}
