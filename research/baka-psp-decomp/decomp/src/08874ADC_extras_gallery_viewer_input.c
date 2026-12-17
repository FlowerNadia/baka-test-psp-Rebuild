typedef struct {u8 p0[0x25];u8 index;u8 p26[3];u8 state;u8 p2a[2];s16 selected;u16 id;u8 mode;u8 p31[0x523];u16 count;u8 p556[10];u32 press,repeat,held;} State4;
extern State4 extras_menu_state;
extern void sound_play_rotating_effect(s32),voice_stop_dialogue(void),extras_gallery_pan(s32);
extern s32 extras_gallery_find_variant(u8,u8,u8),extras_gallery_step_unlocked_row(s32);
s32 extras_gallery_viewer_input(void){
 State4 *p=&extras_menu_state;s32 old,v;
 if(p->held&0x80){if(p->state==1 && p->count==1)extras_gallery_pan(1);zero:return 0;}
 if(p->held&0x20){if(p->state==1 && p->count==1)extras_gallery_pan(0);goto zero;}
 if(p->held&0x40){if(p->state==1 && p->count==2)extras_gallery_pan(2);goto zero;}
 if(p->held&0x10){if(p->state==1 && p->count==2)extras_gallery_pan(3);goto zero;}
 if(p->press&0x4000){sound_play_rotating_effect(1);return 255;}
 if(p->press&0x2000){old=p->index&255;v=extras_gallery_find_variant(p->mode,p->id&255,(p->index+1)&255);if(old!=p->index && v<86){p->selected=v;sound_play_rotating_effect(0);voice_stop_dialogue();return 1;}goto zero;}
 if(p->repeat&0x100){if(extras_gallery_step_unlocked_row(-1))return 1;goto zero;}
 if(p->repeat&0x200){if(extras_gallery_step_unlocked_row(1))return 1;}
 goto zero;
}