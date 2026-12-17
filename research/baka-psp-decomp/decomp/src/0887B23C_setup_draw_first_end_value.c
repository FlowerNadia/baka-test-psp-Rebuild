typedef struct {u8 pad[0x12];s16 opacity;u8 pad2[0x5fa];u8 id,mode;u8 text[0xb0];} TextState;extern TextState setup_scene_state;
extern void setup_draw_end_digit_row(s32,s32,s32,s32,s32,s32,void*,u32);
extern u8 D_00FFFFFF[];
void setup_draw_first_end_value(void){void *text; u8 id;s32 mode,denom,alpha;u32 rgb;
switch(setup_scene_state.mode){
case 0:alpha=setup_scene_state.opacity*255;denom=255;rgb=(u32)D_00FFFFFF;mode=0;id=setup_scene_state.id;text=setup_scene_state.text;break;
case 1:alpha=setup_scene_state.opacity<<7;denom=255;rgb=(u32)D_00FFFFFF;mode=1;id=setup_scene_state.id;text=setup_scene_state.text;break;
case 2:alpha=setup_scene_state.opacity*255;denom=255;rgb=(u32)D_00FFFFFF;mode=1;id=setup_scene_state.id;text=setup_scene_state.text;break;
default:return;}
setup_draw_end_digit_row(128,90,142,mode,2,id,text,(((alpha/denom)&255)<<24)|rgb);}