typedef struct ObjF {u8 p0[0x18];volatile s32 value;u8 p1[0x8c];volatile s32 current;} ObjF;
extern char D_08953BEC[];
extern void cri_report_error_code(s32,const char*,s32);
s32 cri_loader_set_priority(ObjF*p,s32 n){if(!p){cri_report_error_code(0,D_08953BEC,-2);return -2;}p->value=n;p->current=n;return 0;}
extern u8 setup_scene_state[];
extern void memset(void*,s32,s32);
extern void anim_counter_load_preset(void*,s32,s32);
extern void setup_render_player_count_prompt(void);
extern void setup_render_stage_info(void);
extern void choice_anim_set_amplitude(s32);
extern void choice_items_init_wave(void*,s32,s32,s32,s32);
void setup_init_player_count_panel(void){u8*p=setup_scene_state;memset(p+0x1c,0,0x18);p[0x1d]=p[7];anim_counter_load_preset(p+0x20,5,1);setup_render_player_count_prompt();}
void setup_init_stage_panel(void){u8*p=setup_scene_state; s32 v;
memset(p+0x90,0,0x57c);p[0x95]=8;
v=p[0x95]+7;p[0x91]=p[8];v=(v/8)*8;v=v/8;p[0x96]=v;
setup_render_stage_info();anim_counter_load_preset(p+0x5d8,15,1);anim_counter_load_preset(p+0x5ec,5,1);choice_anim_set_amplitude(240);choice_items_init_wave(p+0x600,1,0,0,0);}
void setup_reset_stage_scroll(void){u8*p=setup_scene_state; s32 i=0;u8*q=p;
do{*(s16*)(q+0xa0)=0;i++;q+=2;}while(i<5);
*(s16*)(p+0xaa)=0;*(f32*)(p+0xb0)=0.74f;*(s16*)(p+0xac)=0;*(f32*)(p+0xb4)=1.0f;*(s16*)(p+0xae)=0;p[0x92]=0;p[0x93]=0;p[0x99]=0;p[0x9c]=0;}
