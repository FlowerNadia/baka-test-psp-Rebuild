u32*flip_vec4_sign_bits(u32*a,const u32*b){u32 x=b[0],y=b[1],z=b[2],w=b[3];a[0]=x^0x80000000;a[1]=y^0x80000000;a[2]=z^0x80000000;a[3]=w^0x80000000;return a;}

typedef struct {u16 a,b;} Entry;
extern Entry extras_ending_unlocked_pairs[][12];
u16 extras_ending_get_launch_arg(u8 a,u8 b){u16 r=0;if(b<11)r=extras_ending_unlocked_pairs[a][b].b;return r;}
u16 extras_ending_get_scenario_id(u8 a,u8 b){u16 r=65534;if(b<11)r=extras_ending_unlocked_pairs[a][b].a;return r;}
typedef struct {u8 pad[0x60f];u8 tick;u8 pad2[12];s32 value;} State;
extern State extras_menu_state;
extern s32 ui_counter_step_wrap_or_bounce(s32*);
extern void sprite_draw_centered_scale(s32,s32,s32,s32,s32,f32);
void extras_draw_carousel_center_effect(s32 a){s32 t=extras_menu_state.tick+1;s32 n=(u8)t;extras_menu_state.tick=t;if(n>=40){extras_menu_state.tick=40;if(ui_counter_step_wrap_or_bounce(&extras_menu_state.value))extras_menu_state.tick=0;}sprite_draw_centered_scale(11,180,104,65535,a,(f32)extras_menu_state.value/100.f);}