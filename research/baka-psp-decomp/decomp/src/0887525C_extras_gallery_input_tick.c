typedef struct {u8 pad[0x20];u8 state;u8 p21[11];u16 handle,mode;u8 id;u8 p31[0x53b];u8 task[0x6d];s8 fade;u8 p5da[42];u8 exit;} State3;
extern State3 extras_menu_state;
extern s32 (*fade_api[])(s32);
extern s32 input_map_poll(void*,s32),extras_gallery_load_viewer_tick(void),extras_gallery_viewer_input(void),extras_scroll_tick(void);
extern void extras_return_to_carousel(void),extras_gallery_select_view_mode(u16);
extern u16 extras_gallery_get_image_id(u8,s32,s32);
void extras_gallery_input_tick(void){
State3 *a=&extras_menu_state;s32 r;
switch(a->state){
case 0:
r=input_map_poll(a->task,0);
if(r<-1){if(r<-2)goto check_exit;a->state=0;extras_return_to_carousel();return;}
if(r<0){a->handle=extras_gallery_get_image_id(a->id,a->mode&255,0);a->state=2;break;}
check_exit:if(a->exit)a->state=9;break;
case 1:a->state=0;break;
case 2:if(fade_api[9](16)){a->fade=4;a->state=3;extras_gallery_select_view_mode(a->handle);}break;
case 3:if(extras_gallery_load_viewer_tick())a->state=4;break;
case 4:if(fade_api[8](16))a->state=5;break;
case 5:r=extras_gallery_viewer_input()&255;if(r==255)a->state=6;else if(r==1){extras_gallery_select_view_mode(a->handle);a->state=3;}break;
case 6:if(fade_api[9](16))a->state=7;break;
case 7:a->fade=0;a->state=8;break;
case 8:if(fade_api[8](16))a->state=0;break;
case 9:if(extras_scroll_tick())a->state=0;break;
}
}