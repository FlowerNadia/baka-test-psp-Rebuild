extern void*window_slots[32];
extern void window_begin_open(void*,s32,s32);
void window_slot_begin_open(u8 i,s16 x,s16 y){void*p=window_slots[i];if(p&&i<32)window_begin_open(p,x,y);}
typedef struct{s16 x,y,z,pad;u32 flags;} Info;
extern Info window_sprite_slots[32];
void window_sprite_slot_set(u8 i,s16 x,s16 y,s32 z,u16 flags){if(i<32){Info*p=&window_sprite_slots[i];p->x=x;p->y=y;p->z=z;p->pad=0;p->flags=flags;}}
extern void panel_build_nine_slice_grid(void*,s16,s16),window_scale_grid_about_pivot(void*,s32);
void window_rebuild_grid(void*p,s16 x,s16 y){panel_build_nine_slice_grid(p,x,y);window_scale_grid_about_pivot(p,0);}
void window_set_hidden(s32*p,u8 b){s32 v=0;if(!b)v=4;*p=v;}
