typedef struct {u8 p[7];u8 alpha;s16 x;u8 q[6];} Vert8874;
typedef struct {u8 p[0x144];u8 a,b;} State8874;
extern Vert8874 D_08957588[];
extern State8874 scenario_session;
extern void render_set_vertex_depth(s32);
extern void dialogue_window_scaled_size(s16*,u16*);
extern void render_prepare_untextured_2d(void);
extern void render_submit_triangle_strip(void*,s32);
void dialogue_draw_stack_shading(void){struct {s16 y;u16 alpha;} v; s32 i;u16 alpha;Vert8874*p;if(scenario_session.a&&scenario_session.b){render_set_vertex_depth(5);dialogue_window_scaled_size(&v.y,&v.alpha);v.alpha=(v.alpha*204)/255;alpha=v.alpha;i=0;p=D_08957588;do{p->alpha=alpha;i++;p++;}while(i<4);render_prepare_untextured_2d();D_08957588[1].x=v.y-480;D_08957588[0].x=v.y-480;D_08957588[3].x=v.y-288;D_08957588[2].x=v.y-288;D_08957588[5].x=v.y;D_08957588[4].x=v.y;render_submit_triangle_strip(D_08957588,6);}}