typedef struct {u8 pad[14];u16 first;u8 p[6];u16 second;u8 p2[8];s16 x,y;} Icon;
typedef struct {u8 p[8];s16 alpha;u8 p2[638];s16 fade;} Fade;
typedef struct {u8*data;u32 p[3];} Resource;
extern char D_00FFFFFF;extern Resource sprite_resource_table[];extern Fade D_08B0FEF8;
Icon*battle_get_fighter(u8);void sprite_set_active_resource(s32);void texture_bind_direct(void*,s32,s32);
void sprite_draw_tile_at(s32,s32,s16,s16,u16,s32);
void battle_draw_portrait(u8 i){Icon*p; s32 index; s32 alpha,color;u16 id; s16 x,y; s32 invalid; Fade*f;
p=battle_get_fighter(i);index=i+0x45;sprite_set_active_resource(index);texture_bind_direct(sprite_resource_table[index].data+12,0,0);
invalid=65535;id=p->first;f=&D_08B0FEF8;alpha=f->alpha;color=(alpha<<24)|(s32)&D_00FFFFFF;x=p->x;y=p->y;
if(id!=invalid){sprite_draw_tile_at(0x194,id*0x540000,x,y,65535,color);
alpha=f->alpha;id=p->first;color=(alpha<<24)|(s32)&D_00FFFFFF;x=p->x;y=p->y;}
if(id!=invalid)color=((alpha-f->fade)<<24)|(s32)&D_00FFFFFF;
sprite_draw_tile_at(0x194,p->second*0x540000,x,y,65535,color);
}