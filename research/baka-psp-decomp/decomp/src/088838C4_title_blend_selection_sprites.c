extern u8 D_00FFFFFF[];
void title_draw_row_frame(s32,s16,s16,s32,s32);
s32 title_row_x_offset(s16);
void sprite_draw_id_at(u16,s16,s16,s32,s32);
void title_blend_selection_sprites(s16 x,s16 y,u8 id,u8 t) {
 s32 a=t*255/12;
 s32 c2; s32 c1;
 s32 inv=255-a;
 c2=(a<<24)|(s32)D_00FFFFFF;
 c1=(inv<<24)|(s32)D_00FFFFFF;
 s16 size=t*24/12+8;
 title_draw_row_frame(29,x,y,(u16)size,-1);
 s16 offset=(size*8-64)/24;
 s16 y2=y+offset;
 title_draw_row_frame(26,x,y2,16,c2);
 s16 half=size>>1;
 s16 posy=y+half;
 s16 posx=x+title_row_x_offset(posy);
 sprite_draw_id_at(id+10,posx,posy,65535,c1);
 sprite_draw_id_at(id+4,posx,posy,65535,c2);
}