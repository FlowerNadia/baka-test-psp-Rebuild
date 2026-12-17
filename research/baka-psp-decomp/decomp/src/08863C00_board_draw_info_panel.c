typedef struct {u8 active,a,b,visible,c,d;s16 alpha;} Panel79;
extern u8 D_00FFFFFF[];
extern struct {u8 pad[0x370];s32 obj;} sprite_resource_table;
extern struct {u8 pad[0x2f];u8 value;} scenario_session;
extern struct {u8 pad[0x47];u8 current,pad2,max;} board_scene_state;
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(s32,s32,s32);
extern void board_draw_framed_window(s32,s32,s32,s32);
extern void sprite_draw_x_advance_at(s32,s32,s32,s32,s32,s32);
extern void sprite_draw_id_at(s32,s32,s32,s32,s32);
extern void board_info_panel_draw_map(Panel79*,s32,s32,s32);
extern void board_info_panel_draw_counters(Panel79*,s32,s32,s32);
extern void ui_draw_digit_symbol_at(s32,s32,s32,s32,s32);
extern void ui_draw_two_digits_at(s32,s32,s32,s32,s32,s32);
typedef struct { s32 value; } Coord;
static inline void number79(Coord nc,s32 max,s32 rx,s32 ny,s32 col){
s32 n=nc.value;
if(max>=n)ui_draw_two_digits_at(17,n,rx,ny,col,0);
else ui_draw_two_digits_at(17,max,rx,ny,col,0);
}
static inline void drawPanel79(Panel79 *obj,s32 x,Coord yc,s32 adjusted){
s32 lowerY,rightX,topY,numberY,leftX,n,iconX,numX; s32 y=yc.value; s32 X=x,Y=y;
sprite_set_active_resource(0x37);
texture_bind_with_offsets(sprite_resource_table.obj+12,0,0);
board_draw_framed_window(X,Y,adjusted,2);
leftX=(s16)(X-10);
lowerY=(s16)(Y+108);
sprite_draw_x_advance_at(28,104,leftX,lowerY,65535,adjusted);
rightX=(s16)(X+94);
sprite_draw_id_at(29,rightX,lowerY,65535,adjusted);
sprite_draw_id_at(181,(s16)(X-8),(s16)(Y+110),65535,adjusted);
board_info_panel_draw_map(obj,X,Y,adjusted);
board_info_panel_draw_counters(obj,X,Y,adjusted);
iconX=(s16)(X+8);topY=(s16)(Y+4);
sprite_draw_id_at(11,iconX,topY,65535,adjusted);
numX=(s16)(X+44);numberY=(s16)(y+4);
ui_draw_digit_symbol_at(8,scenario_session.value+1,numX,numberY,adjusted);
sprite_draw_id_at(13,(s16)(X+68),topY,65535,adjusted);
{Coord nc;nc.value=board_scene_state.current+1;number79(nc,board_scene_state.max,rightX,numberY,adjusted);}
}
void board_draw_info_panel(Panel79 *obj,s16 x,s16 y,s32 color){
s32 lowerY,rightX,topY,numberY,leftX; s32 alpha,adjusted,n,X,Y;
u32 product;
if(obj->active && obj->visible && obj->alpha>0){
X=x;Y=y;
product=((u32)(color&0xff000000)>>24)*obj->alpha;
alpha=(s16)(product/255U)<<24;
adjusted=alpha|(color&(s32)D_00FFFFFF);
{Coord yc;yc.value=y;drawPanel79(obj,x,yc,adjusted);}
}
}
