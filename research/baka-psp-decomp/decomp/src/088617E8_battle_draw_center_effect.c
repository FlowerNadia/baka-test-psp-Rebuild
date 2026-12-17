typedef struct St3 {u8 p0[5];u8 mode;u8 p6[2];s16 alpha;u8 pa[8];s16 x; s16 dx;u8 p16[6];u8 enabled;u8 p1d[8];u8 visible,index;} St3;
extern St3 D_08B0FEF8;extern u8 D_00FFFFFF[],D_00C80180[];
extern s32 sprite_resource_table[];
void sprite_set_active_resource(s32);void texture_bind_with_offsets(s32,s32,s32);
void sprite_draw_tile_at(s32,u32,s16,s32,s32,u32);
void sprite_tile_set_pos_color(s16,s32,s32,u32);
void sprite_tile_draw_id_uv(s32,u32,s32,s32);
void battle_draw_center_effect(void){
 s32 flag; s16 pos; s32 x;u32 color,tex;u8 index; s32 y;u8 enabled;
 if(D_08B0FEF8.visible){
 sprite_set_active_resource(0x47);texture_bind_with_offsets(sprite_resource_table[0x11c]+12,0,0);
 color=(D_08B0FEF8.alpha<<24)|(u32)D_00FFFFFF;
 enabled=D_08B0FEF8.enabled;x=D_08B0FEF8.dx; x+=D_08B0FEF8.x;index=D_08B0FEF8.index;
 if(enabled){
 if(D_08B0FEF8.mode==1){pos=x+0x98;y=0x58;flag=1;}else{pos=x+0xe8;y=0x58;flag=0;}
 tex=index*0x60+0x1480000;
 sprite_tile_set_pos_color(pos,y,0xffff,color);
 sprite_tile_draw_id_uv(0x18d,tex,flag,0);
 }else sprite_draw_tile_at(0x18c,(u32)(D_00C80180+index*0x400000),(s16)(x+0xd0),0x8a,0xffff,color);
 }
}