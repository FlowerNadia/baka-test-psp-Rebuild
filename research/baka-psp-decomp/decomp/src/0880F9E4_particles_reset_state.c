typedef struct{u8 a,b;u16 c;u8 pad[0x181e];u16 counter;} State;
extern State D_089693C0;
typedef struct{u8 pad[0x1d0];u8 a,b,c,d;s32 e;} UI;extern UI dialogue_script_state;
extern s32 D_08930A70[4][4];
extern void particles_setup(u8,u8,u16,u16,u16,u16,s32,s32);
extern void render_set_vertex_depth(u16);extern void particles_draw(u8,u8,u8,u16);
extern s32 particles_active(s32);
void particles_reset_state(void){D_089693C0.a=0;D_089693C0.b=0;D_089693C0.c=1;}
s32 particles_start_preset(u8 a,u8 b,u8 c,u8 d){s32*p=D_08930A70[d];particles_setup(a,b,p[0],p[1],p[2],p[3],0,1);dialogue_script_state.c=a;dialogue_script_state.d=b;dialogue_script_state.a=0;dialogue_script_state.b=c;dialogue_script_state.e=d;return 1;}
void particles_draw_layer(u8 a,u16 b,s32 c){if(b){render_set_vertex_depth((u16)c);particles_draw(dialogue_script_state.a,dialogue_script_state.b,a,b);}}
s32 particles_fade_out_step(u8 a,u8 b){if((a|b)==0){if(!particles_active(2))return 0;}if(b==2){D_089693C0.counter-=16;if(D_089693C0.counter<256)return 0;}particles_reset_state();dialogue_script_state.c=0;dialogue_script_state.d=0;dialogue_script_state.a=1;return 1;}