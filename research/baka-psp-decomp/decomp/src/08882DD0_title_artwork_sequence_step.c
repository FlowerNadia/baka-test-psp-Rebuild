typedef struct {u8 a[92];u16 a5c,a5e;u8 b[12];u8 state;u8 c[87];u8 id;} S;
extern S title_scene_state;
extern void voice_play_group_for_character(s32,u8),title_pick_variant(void);
extern s32 title_upload_variant_tick(void),title_blink_start_prompt(void),title_slide_open_tick(void),title_open_row_animation_tick(void),title_fade_selection_in(void);
s32 title_artwork_sequence_step(void){S*p=&title_scene_state;
switch(p->state){
case 0:title_pick_variant();p->state=2;
case 2:if(title_upload_variant_tick()){p->state=1;voice_play_group_for_character(70,p->id);}break;
case 1:if(title_blink_start_prompt()){p->a5e=255;p->state=3;}break;
case 3:if(title_slide_open_tick())p->state=4;break;
case 4:if(title_open_row_animation_tick())p->state=5;break;
case 5:if(title_fade_selection_in())p->state=6;break;
default:p->a5c=0;p->state=0;return 1;
}return 0;}