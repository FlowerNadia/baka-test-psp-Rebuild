extern s32 window_slots[];
extern void window_get_inner_origin(s32,s32,s32);
extern void memset(s32,s32,s32);
extern void window_rebuild_grid(s32,s32,s32,s32,s32);
void panel_get_inner_origin(s32 a,s32 b,s32 c){u8 i=a;s32 p=window_slots[i];if(p&&i<32)window_get_inner_origin(p,b,c);}
void panel_clear_slot(s32 a){s32 i=a&255;if(i<32){s32*p=&window_slots[i];if(*p)memset(*p,0,256);*p=0;}}
void panel_set_rect(s32 a,s32 b,s32 c,s32 d,s32 e){s16 cc=c,bb=b;u8 i=a;s32 p=window_slots[i];if(p&&i<32)window_rebuild_grid(p,bb,cc,d,e);}
typedef struct{s16 x,y;u16 z,pad;s32 id;} R;
extern R window_sprite_slots[];
extern s16 window_vertex_scratch[];
extern void sprite_draw_id_with_state(s32,void*,u16,s16);
void window_sprite_slot_draw(s32 a){s32 i=a&255;if(i<32){R*p=&window_sprite_slots[i];s16 x=p->x; s16 *out=&window_vertex_scratch[0]; s16 y=p->y;out[4]=x;u16 z=p->z;window_vertex_scratch[5]=y;s32 id=p->id;window_vertex_scratch[6]=z;window_vertex_scratch[7]=0;sprite_draw_id_with_state(id&65535,window_vertex_scratch,z,y);}}