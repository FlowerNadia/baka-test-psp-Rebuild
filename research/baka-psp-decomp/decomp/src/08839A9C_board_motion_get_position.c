typedef struct {s16 x,y;} Point;
typedef struct {f32 x,y,dx,dy;Point pos,target;u16 elapsed,duration;} Motion;
Point board_motion_get_position(Motion *p){Point r=p->pos;return r;}
static inline Point shiftPoint(Point r,s16 x,s16 y){Point v;v.x=r.x+x;v.y=r.y+y;return v;}
Point board_motion_get_draw_origin(Motion *p){return shiftPoint(p->pos,0,-20);}
void board_motion_compute_velocity(Motion *p){f32 x,y;f32 tx=p->target.x,ty=p->target.y;x=p->x;y=p->y;p->dx=tx-x;p->dy=ty-y;if(p->duration){p->dx/=(f32)p->duration;p->dy/=(f32)p->duration;}else {p->dx=0.f;p->dy=0.f;}p->elapsed=0;p->pos.x=(s32)x;p->pos.y=(s32)y;}
extern s32 board_round_event_is_enabled(s32);
typedef struct {u8 a[0x58];s32 handle;} G1;
typedef struct {u8 a[0x2e];u8 flag,index;u8 b[0xd70];u16 mode;} G2;
extern G1 board_scene_state;extern G2 scenario_session;
s32 board_select_music_id(void){if(board_round_event_is_enabled(board_scene_state.handle))return 4;
if(scenario_session.flag){switch(scenario_session.mode){case 0:case 1:case 2:return 1;case 3:case 4:case 5:return 2;case 6:case 7:return 3;}}
return scenario_session.index+1;}