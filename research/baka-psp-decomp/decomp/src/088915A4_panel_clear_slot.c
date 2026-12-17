extern void *window_slots[];
extern void window_get_inner_origin(void*,s16*,s16*);
extern void memset(void*,s32,s32);
extern void window_rebuild_grid(void*,s16,s16,s32,s32);
void panel_get_inner_origin(s32 a,s16*b,s16*c){s32 i=a&255;void*p=window_slots[i];if(p&&i<32)window_get_inner_origin(p,b,c);}
void panel_clear_slot(s32 a){s32 i=a&255;if(i<32){void**p=&window_slots[i];if(*p)memset(*p,0,256);*p=0;}}
void panel_set_rect(s32 a,s16 b,s16 c,s32 d,s32 e){s32 i=a&255;void*p=window_slots[i];if(p&&i<32)window_rebuild_grid(p,b,c,d,e);}
typedef struct{s16 x,y;u16 z,pad;s32 id;} R;
extern R window_sprite_slots[];
extern s16 window_vertex_scratch[];
extern void sprite_draw_id_with_state(s32);
void window_sprite_slot_draw(s32 a){s32 i=a&255;if(i<32){R*p=&window_sprite_slots[i];s16 y=p->y;window_vertex_scratch[4]=p->x;u16 z=p->z;window_vertex_scratch[5]=y;window_vertex_scratch[6]=z;window_vertex_scratch[7]=0;sprite_draw_id_with_state(p->id&65535);}}