extern struct {u8 pad[8];s16 alpha;} D_08B0FEF8;
extern struct {u8 pad[0x420];u8 *p;} sprite_resource_table;
extern u8 D_00FFFFFF[];
extern void sprite_set_active_resource(s32);
extern void texture_bind_direct(void*,s32,s32);
extern void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32);
extern void *battle_get_fighter(u8);
void battle_draw_point_bar(u8 arg0) {
 f32 ratio; s32 color; s32 x; s32 id; u16 y=0x104; s16 w;
 color=(D_08B0FEF8.alpha<<24)|(s32)D_00FFFFFF;
 x=6; if(arg0==1)x=0x156;
 sprite_set_active_resource(0x42);
 texture_bind_direct(sprite_resource_table.p+12,0,0);
 sprite_draw_horizontal_strip_at(0x179,(u16)x,y,0x74,0xFFFF,color);
 ratio=(f32)*(s16*)((u8*)battle_get_fighter(arg0)+0x10)/10000.0f;
 id=0x17C; if(ratio<=0.7f)id=0x17F; if(ratio<=0.3f)id=0x182;
 x=(s16)(x+2); w=(s32)(ratio*120.0f);
 if(arg0==1)x=(s16)(x-w+120);
 if(w>0)sprite_draw_horizontal_strip_at((u16)id,(u16)x,0x106,(u16)w,0xFFFF,color);
}