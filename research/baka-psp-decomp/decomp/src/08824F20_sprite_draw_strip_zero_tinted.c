typedef struct {u16 id;u8 p[6];s32 value[5];} Rec251;
extern Rec251 sprite_anim_slots[],sprite_anim_presets[];
extern u32 sprite_resource_table[][4];extern s32 sprite_active_resource;
extern void ui_counter_copy_progress(void*,const void*);
extern void libc_copy_bytes(void*,const void*,s32);
extern void sprite_set_pos_color(s32,s32,s32,s32);
extern void sprite_draw_vertical_strip(s32,s32);
extern void sprite_set_pos_alpha_rgb(s32,s32,s32,s32,u32);
extern void sprite_draw_horizontal_strip(s32,s32);
void sprite_anim_reset_counter(u8 n){if(n<20)ui_counter_copy_progress(sprite_anim_slots[n].value,sprite_anim_presets[n].value);}
void sprite_anim_init_slot(u8 n,u16 id){if(id<sprite_resource_table[sprite_active_resource][3]&&n<20){Rec251*p=&sprite_anim_slots[n];libc_copy_bytes(p,&sprite_anim_presets[n],28);p->id=id;}}
void sprite_draw_id_frame_at(u16 a,s16 b,s16 c,u16 d,s32 e,s32 f){sprite_set_pos_color(b,c,e,f);sprite_draw_vertical_strip(a,d);}
void sprite_draw_strip_zero_tinted(s16 a,s16 b,u16 c,s32 d,s32 e,u8 f){u32 color=0x808080;if(f==1)color=0xffffff;sprite_set_pos_alpha_rgb(a,b,d,e,color);sprite_draw_horizontal_strip(0,c);}