typedef struct {u8 pad[0x12];s16 fade;u8 pad2[0x5f9];u8 flag,pad3,state;u8 pad4[0x10];u8 payload[128];} Obj;extern Obj setup_scene_state;extern u8 D_00FFFFFF;
void setup_draw_end_digit_row(s32,s32,s32,s32,s32,u8,void*,u32);
void setup_draw_second_end_value(void){s32 n,mode,divisor;void*p;u8 flag;u32 color;switch(setup_scene_state.state){
case 0:n=setup_scene_state.fade*128;divisor=255;color=(u32)&D_00FFFFFF;mode=2;flag=setup_scene_state.flag;p=setup_scene_state.payload;break;
case 1:n=setup_scene_state.fade*255;divisor=255;color=(u32)&D_00FFFFFF;mode=0;flag=setup_scene_state.flag;p=setup_scene_state.payload;break;
case 2:n=setup_scene_state.fade*255;divisor=255;color=(u32)&D_00FFFFFF;mode=1;flag=setup_scene_state.flag;p=setup_scene_state.payload;break;
default:return;}
setup_draw_end_digit_row(128,126,143,mode,2,flag,p,((n/divisor&255)<<24)|color);}