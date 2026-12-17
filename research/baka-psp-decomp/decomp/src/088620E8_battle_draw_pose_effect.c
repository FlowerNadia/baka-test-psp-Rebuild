typedef struct {u8 p[8];s16 alpha;u8 q[5];u8 timer;u8 r[2];s16 x,a;u8 s[14];u8 active;} S20E8;
typedef struct {u8 p[0x14];u16 kind;u8 q[14];s16 x,y;} O20E8;
typedef struct {u8 p[0x470];u8 *object;} T20E8;
extern u8 D_00FFFFFF[];
extern S20E8 D_08B0FEF8;extern T20E8 sprite_resource_table;
extern s16 D_0893EC60[][2],D_0893EC68[][2],D_0893EC70[][2];
O20E8 *battle_get_fighter(s32);void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);
void sprite_tile_set_pos_color(s16,s16,u16,u32);void sprite_tile_draw_id_uv(s32,s32,u16,s32);
void battle_draw_pose_effect(s32 arg) {
 s32 id=arg&255;O20E8 *o;u32 color;s32 flip; s32 value;
 if(D_08B0FEF8.active) {
 o=battle_get_fighter(id);
 flip=0;
 color=D_08B0FEF8.alpha<<24;
 color|=(u32)D_00FFFFFF;
 if(id==0) flip=1;
 sprite_set_active_resource(71);
 texture_bind_with_offsets(sprite_resource_table.object+12,0,0);
 switch((s32)o->kind) {
 case 398:
 {s16 *pos; s32 ox=o->x; pos=D_0893EC60[id];s16 x=ox+pos[0]+D_08B0FEF8.a+D_08B0FEF8.x; s16 y=o->y+pos[1];
 value=D_08B0FEF8.timer*130+0x580000;
 sprite_tile_set_pos_color(x,y,65535,color);}
 sprite_tile_draw_id_uv(392,value,flip&65535,0);break;
 case 399:
 {s16 *pos; s32 ox=o->x; pos=D_0893EC68[id];s16 x=ox+pos[0]+D_08B0FEF8.a+D_08B0FEF8.x; s16 y=o->y+pos[1];
 value=D_08B0FEF8.timer*144;
 sprite_tile_set_pos_color(x,y,65535,color);}
 sprite_tile_draw_id_uv(391,value,flip&65535,0);break;
 case 400:
 {s16 *pos; s32 ox=o->x; pos=D_0893EC70[id];s16 x=ox+pos[0]+D_08B0FEF8.a+D_08B0FEF8.x; s16 y=o->y+pos[1];
 value=D_08B0FEF8.timer*106+0x980000;
 sprite_tile_set_pos_color(x,y,65535,color);}
 sprite_tile_draw_id_uv(393,value,flip&65535,0);break;
 }
 }
}