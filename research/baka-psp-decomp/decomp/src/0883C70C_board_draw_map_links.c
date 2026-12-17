extern u8 dialogue_script_state[],board_map_data[];typedef struct{u8 pad[0x3e];s16 n;} StateC7;extern StateC7 board_scene_state;
extern s32 (*fade_api[16])(void);
extern s32 msg_step_alpha(s32,s32),msg_scaled_step(s32);
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),board_draw_tile_links(u8);
extern void *sprite_resource_table[];
typedef struct {s8 active,enabled;u8 id;s8 flag;u8 frame,tick;} Anim;
typedef struct {u32 value,time;} Frame;
typedef struct {Frame f[8];u32 pad;u16 count,loop;} AnimDef;
extern AnimDef*exam_subject_record(u8);
extern void board_map_anim_reset(Anim*);
s32 dialogue_slot_window_fade_out_step(void){if(dialogue_script_state[0x261]&&dialogue_script_state[0x249]==1){if(fade_api[3]())msg_step_alpha(255,0);else if(!msg_step_alpha(msg_scaled_step(16),0))return 0;}return 1;}
void board_draw_map_links(void){s32 i;if(board_scene_state.n<=0){sprite_set_active_resource(78);texture_bind_with_offsets((u8*)sprite_resource_table[0x138]+12,0,0);for(i=0;i<board_map_data[9];i++)board_draw_tile_links(i);}}
void board_map_anim_advance(Anim*a){AnimDef*d=exam_subject_record(a->id);s32 f,t;if(d->count>=8)a->frame=0;f=a->frame;t=a->tick+1;a->tick=t;if((u32)(t&255)>=d->f[f].time){a->tick=0;f++;a->frame=f;if((f&255)>=d->count)a->frame=d->loop;}}
void board_map_anim_start(Anim*a,u8 n){board_map_anim_reset(a);a->id=n;a->active=1;a->enabled=1;if(a->id>=8)a->id=0;a->flag=1;}