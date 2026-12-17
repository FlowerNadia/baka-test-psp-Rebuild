typedef struct {u8 p[8];f32 value;u8 q[6];u16 flag;u8 r[4];s32 enabled;u8 t[4];u16 w,h,x,y;} ConfigEC;
typedef struct {u16 id;u8 p[6];s32 size;u8 q[4];s32 data;f32 sx,sy;} StateEC;
extern ConfigEC group7_anim_configs[];extern StateEC group7_anim_state;extern s32 group7_anim_handle;extern void (*game_heap_api[])(s32);
extern void gim_texture_update_render_flags(s32,s32,s32),gim_texture_set_lod_bias(s32,f32);
extern s32 gim_texture_create(s32),gim_texture_load_buffer(s32,s32,s32,s32);
extern void group7_anim_set_ready(s32),group7_anim_set_paused(s32);
void group7_anim_apply_flag_100(void){if(group7_anim_configs[group7_anim_state.id].enabled){gim_texture_update_render_flags(group7_anim_handle,256,-1);return;}gim_texture_update_render_flags(group7_anim_handle,256,0);}
void group7_anim_compute_scale(void){ConfigEC*p=&group7_anim_configs[group7_anim_state.id];s32 x=p->x,w=p->w,y=p->y,h=p->h;group7_anim_state.sx=(f32)(x/w);group7_anim_state.sy=(f32)(y/h);}
void group7_anim_apply_render_flags(void){if(group7_anim_configs[group7_anim_state.id].flag){gim_texture_update_render_flags(group7_anim_handle,1,-1);gim_texture_update_render_flags(group7_anim_handle,2,-1);gim_texture_set_lod_bias(group7_anim_handle,group7_anim_configs[group7_anim_state.id].value);}else{gim_texture_update_render_flags(group7_anim_handle,1,0);gim_texture_update_render_flags(group7_anim_handle,2,0);}}
s32 group7_anim_load_from_buffer(void){s32 t=gim_texture_create(0);group7_anim_handle=t;if(gim_texture_load_buffer(t,group7_anim_state.data,group7_anim_state.size,0)){group7_anim_set_ready(1);group7_anim_set_paused(0);if(group7_anim_state.data==0){}else{game_heap_api[3](group7_anim_state.data);group7_anim_state.data=0;}return 1;}return 0;}