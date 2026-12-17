typedef struct {u8 pad[0x21];u8 step,active;u8 p23[6];u8 mode;u8 p2a[2];u16 id;u8 p2e[0x522];u16 first,second;} State;
typedef struct {void (*p[8])(void);void (*end)(void);void (*tick)(void);} Ops;
typedef struct {void *p[8];s32 (*end)(s32);s32 (*start)(s32);} Ops2;
extern State extras_menu_state;extern volatile Ops scene_api;extern Ops2 fade_api;
extern s32 slot_prepare_and_show(u32,s32,s32);extern void extras_gallery_reset_pair_view(void);extern s32 texture_upload_selected_group4_step(void);
u32 extras_gallery_load_viewer_tick(void){
 u16 id=extras_menu_state.id;
 if(id>=86)return 1;
 scene_api.tick();
 if(extras_menu_state.mode==0){
 if(!extras_menu_state.active){
 if(slot_prepare_and_show(1,id,16)){extras_menu_state.step=0;extras_menu_state.active=0;scene_api.end();return 1;}
 }else switch((s32)extras_menu_state.step){
 case 0:if(fade_api.start(16))extras_menu_state.step++;break;
 case 1:if(slot_prepare_and_show(1,id,16)){extras_menu_state.active=0;extras_menu_state.step++;}break;
 case 2:if(fade_api.end(16))extras_menu_state.step++;break;
 default:extras_menu_state.step=0;scene_api.end();return 1;
 }
 }else if(extras_menu_state.mode==1){
 switch((s32)extras_menu_state.step){
 case 0:if(fade_api.start(16)){scene_api.tick();extras_gallery_reset_pair_view();extras_menu_state.step++;}break;
 case 1:if(slot_prepare_and_show(1,extras_menu_state.first,256))extras_menu_state.step++;break;
 case 2:if(slot_prepare_and_show(1,extras_menu_state.second,256)){extras_menu_state.step++;extras_menu_state.active=1;}break;
 case 3:if(fade_api.end(16))extras_menu_state.step++;break;
 default:extras_menu_state.step=0;scene_api.end();return 1;
 }
 }else{
 switch((s32)extras_menu_state.step){
 case 0:if(fade_api.start(16)){scene_api.tick();extras_menu_state.step++;}break;
 case 1:if(texture_upload_selected_group4_step()){extras_menu_state.step++;extras_menu_state.active=2;}break;
 case 2:if(fade_api.end(16))extras_menu_state.step++;break;
 default:extras_menu_state.step=0;scene_api.end();return 1;
 }
 }return 0;
}