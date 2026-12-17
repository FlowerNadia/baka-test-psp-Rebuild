extern s32 fade_state[3];extern void fade_set_level(void);extern void render_set_vertex_depth(s32);extern void(*fade_vertex_builders[])(s32,s32);extern void(*fade_draw_functions[])(s32);
void fade_reset(void){fade_state[1]=0;fade_state[2]=0;fade_set_level();}
s32 fade_step_from_black(s32 a){s32 t=fade_state[0]+a;fade_state[0]=t;if(t>0){fade_state[0]=0;fade_state[2]=0;return 1;}return 0;}
s32 fade_step_to_black(s32 a){s32 t=fade_state[0]-a; s32 v;if(fade_state[0]!=-255){fade_state[0]=t;v=-255;if(t>=-255)v=t;fade_state[0]=v;return 0;}fade_state[2]=0;return 1;}
void fade_build_and_draw(s32 a,s32 b,s32 c){if(b<5){render_set_vertex_depth(65535);fade_vertex_builders[b](a,c);fade_draw_functions[b](a);}}