typedef struct {u8 p[16];s16 alpha;u8 q[180];u16 scale;} State;
typedef struct {u8 p[0x650];void *ptr;} Resource;
extern State setup_scene_state;extern Resource sprite_resource_table;extern u8 D_0070017C[],D_00FFFFFF[];extern s16 setup_stage_legend_sprite_ids[];
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),sprite_draw_id_at(s32,s32,s32,s32,u32),sprite_draw_tile_at(s32,void*,s32,s32,s32,u32);
static inline void icon(s16 x,s16 y,void*p,u32 color,s32 mask){sprite_draw_tile_at(93,p,x,y,mask,color);}
static inline void textrow(s32 id,s16 x,s32 y,u32 color,s32 mask){sprite_draw_id_at(id,x,(s16)(y+2),mask,color);}
void setup_draw_stage_legend(void){s16 *ids; s16 y;s32 i;u32 color;char *p;s32 mask,step;
color=(setup_scene_state.alpha*setup_scene_state.scale/255)&255;
if(color){color=(color<<24)|(u32)D_00FFFFFF;y=148;sprite_set_active_resource(101);texture_bind_with_offsets((char*)sprite_resource_table.ptr+12,1,1);i=0;ids=setup_stage_legend_sprite_ids;mask=65535;step=0xA0000;p=(char*)D_0070017C;do{textrow((u16)*ids,370,y,color,mask);icon(382,y,p,color,mask);y+=18;i++;ids++;p+=step;}while(i<6);}}
