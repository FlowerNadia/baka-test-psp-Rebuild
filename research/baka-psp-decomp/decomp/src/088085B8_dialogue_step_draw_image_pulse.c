typedef struct { u8 p[0x1e0];u8 step;u8 p1;s8 direction;u8 delay,active,flag;u16 alpha;u8 pad[0x42c-0x1e8];u8 timer;} Fade;
extern Fade dialogue_script_state; extern u8 D_00FFFFFF[];
void render_set_vertex_depth(u16,u16); void texture_bind_selected_group4(void); void texture_strip_480_set_position(s16,s16); void texture_draw_selected_group4(u32);
#define B(o) (*(u8*)((u8*)&dialogue_script_state+(o)))
#define H(o) (*(u16*)((u8*)&dialogue_script_state+(o)))
void dialogue_step_draw_image_pulse(s16 x,s16 y,s32 id) {
s32 timer; s32 alpha;
u8 flag=dialogue_script_state.flag;
if(flag) dialogue_script_state.timer=dialogue_script_state.delay;
if(dialogue_script_state.direction==0){
 timer=dialogue_script_state.timer+1; dialogue_script_state.timer=timer;
 if((u8)timer>=dialogue_script_state.delay){
 dialogue_script_state.timer=dialogue_script_state.delay; alpha=dialogue_script_state.alpha+dialogue_script_state.step; dialogue_script_state.alpha=alpha;
 if((u16)alpha>=255){dialogue_script_state.direction=1; dialogue_script_state.alpha=255; dialogue_script_state.timer=0;}
 }
}else{
 timer=dialogue_script_state.timer+1; dialogue_script_state.timer=timer;
 if((u8)timer>=dialogue_script_state.delay){
 dialogue_script_state.timer=dialogue_script_state.delay; alpha=dialogue_script_state.alpha-dialogue_script_state.step; dialogue_script_state.alpha=alpha;
 if((u16)alpha>=255){dialogue_script_state.direction=0;dialogue_script_state.alpha=0;dialogue_script_state.timer=0;if(flag)dialogue_script_state.active=0;}
 }
}
if(dialogue_script_state.active&&dialogue_script_state.alpha){render_set_vertex_depth(id&65535,dialogue_script_state.alpha);texture_bind_selected_group4();texture_strip_480_set_position(x,y);texture_draw_selected_group4((dialogue_script_state.alpha<<24)|(u32)D_00FFFFFF);}
}