extern const u16 D_08930D16[];
extern struct {u8 pad[0x14];u8 icon[4],kind[4],count[4];u16 value[10];} D_0896ABFC;
void sprite_draw_id_at(u16,s16,s16,u16,s32);
void sprite_draw_tile_at(s32,u8*,s16,s16,u16,s32);
void sprite_draw_x_advance_at(u16,u16,s16,s16,u16,s32);
u8*sprite_get_packed_uv(s32);
void sprite_draw_horizontal_strip_at(u16,u16,u16,s32,u16,s32);
void ui_draw_decimal_at(s32,u16,s16,s16,s32,s32,s32);
void scene22_draw_ranked_row(u8 id,s16 x,s16 y,s32 color){
s32 i;s16 xx=x,yy=y,sprite;i=0;
const u16*width=D_08930D16;u16 mask=65535;u8*base;s32 icon;
do{sprite_draw_x_advance_at((i+13)&65535,*width,xx,yy,mask,color);i++;xx+=*width;width++;}while(i<5);
sprite=id+64;xx=x+12;yy=y+10;sprite_draw_id_at(sprite&65535,xx,yy,mask,color);
xx=x+0x74;yy=y+6;base=sprite_get_packed_uv(1);icon=D_0896ABFC.icon[id];
sprite_draw_tile_at(1,base+(icon%3)*0x48+(icon/3)*0x120000,xx,yy,mask,color);
xx=x+0x56;yy=y+0x18;sprite_draw_id_at(0x4B,xx,yy,mask,color);
xx=x+0x62;ui_draw_decimal_at(11,D_0896ABFC.value[id],xx,yy,color,0,6);
xx=x+0xA2;sprite_draw_id_at(0x4C,xx,yy,mask,color);
xx=x+0xAE;ui_draw_decimal_at(11,D_0896ABFC.count[id],xx,yy,color,0,3);
sprite=D_0896ABFC.kind[id]*3+35;xx=x+0xD0;yy=y+6;sprite_draw_horizontal_strip_at(sprite&65535,xx&65535,yy&65535,24,mask,color);
xx=x+0xD2;yy=y+8;base=sprite_get_packed_uv(3);
sprite_draw_tile_at(3,base+D_0896ABFC.icon[id]*36,xx,yy,mask,color);}