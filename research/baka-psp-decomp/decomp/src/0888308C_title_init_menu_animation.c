typedef struct Ops Ops;struct Ops {void *pad[5];void(*f14)(s32);void *pad18[10];void(*f40)(s32);void*pad44;s32(*f48)(void);};
extern Ops scene_api;
typedef struct T2 T2;struct T2{void*pad[19];s32(*f)(void*,s32,s32);};extern T2 D_0893C00C;
typedef struct {u8 pad[0x58];s16 active;u8 pad5a[4];u8 mode;u8 pad5f[3];u8 pending;u8 rest[0x70-0x63];u8 flag;u8 pad71[3];s16 x,y,z;u8 pad7a[0x90-0x7a];u8 a[12],b[12],c[32];} UIState;
extern UIState system_menu_work,title_scene_state;
extern s32 sprite_dialog_poll(UIState*),input_map_poll(UIState*,s32);
extern void game_set_next_scene(s32,s32,s32,s32),choice_anim_set_amplitude(s32),choice_items_init_wave(void*,s32,s32,s32,s32),toggle_state_init(void*,s32,s32,s32,s32);
void system_menu_change_scene(u8 a,u16 b,u16 c){game_set_next_scene(b,c,65535,65535);scene_api.f40(scene_api.f48());scene_api.f14(a);}
s32 system_menu_poll_input(void){s32 r;if(system_menu_work.mode<2 && system_menu_work.active){if(system_menu_work.pending){r=sprite_dialog_poll(&system_menu_work);switch(r){case 1:return 1;case 2:system_menu_work.pending=0;break;}}else return (u8)input_map_poll(&system_menu_work,0);}return 0;}
void title_init_menu_animation(void){title_scene_state.flag=0;title_scene_state.x=255;title_scene_state.y=255;title_scene_state.z=0;choice_anim_set_amplitude(0x88);choice_items_init_wave(title_scene_state.a,1,0,1,0);choice_items_init_wave(title_scene_state.b,1,0,1,0);toggle_state_init(title_scene_state.c,0x4e,16,1,1);}
s32 title_fade_selection_out(void){s32 a=D_0893C00C.f(&title_scene_state.x,16,0);if((u8)(a+D_0893C00C.f(&title_scene_state.y,16,0))>=2)return 1;return 0;}